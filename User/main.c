#include "stm32f10x.h"                  // Device header
#include "Encoder.h"
#include "OLED.h"
#include "CountSensor.h"
#include "Delay.h"
#include "LED.h"
#include "Menu.h"
#include "Timer.h"
#include "Key.h"

uint8_t Menu_Num = 1;
uint8_t Menu_Grade = 1;
uint8_t Menu_Control = 0;
uint8_t Menu_PID = 0;
uint8_t Control = 2;
uint8_t PID = 2;
uint8_t LED_speed = 1;
uint8_t LED_dir = 1;
int16_t kp;
int16_t ki;
int16_t kd;
uint8_t Definite;

int main()
{
	int16_t i=0;
	
	OLED_Init();
	Timer_Init();
	Key_Init();
	OLED_Menu_Father(Menu_Num);
	
	while(1)
	{
		if(Encoder_Check(Encoder_Turn1))
		{
			if(Definite == 1 && Menu_PID == 1)
			{
				switch(PID)
				{
					case 2:
						kp ++;
						break;
					case 3:
						ki ++;
						break;
					case 4:
						kd ++;
						break;
				}
				OLED_Clear();
				OLED_ShowChar(1 ,15 ,'E');
				if(kp < 0)
					{
						OLED_ShowChar(2 ,12 ,'-');
						OLED_ShowFloat11(2 ,13 ,0 - kp/2);
					}
					else
					{
						OLED_ShowFloat11(2 ,13 ,kp/2);
					}
					if(ki < 0)
					{
						OLED_ShowChar(3 ,12 ,'-');
						OLED_ShowFloat11(3 ,13 ,0 - ki/2);
					}
					else
					{
						OLED_ShowFloat11(3 ,13 ,ki/2);
					}
					if(kd < 0)
					{
						OLED_ShowChar(4 ,12 ,'-');
						OLED_ShowFloat11(4 ,13 ,0 - kd/2);
					}
					else
					{
						OLED_ShowFloat11(4 ,13 ,kd/2);
					}
					OLED_Menu_PID(PID);
			}
		}
		else if(Encoder_Check(Encoder_Turn2))
		{
			if(Definite == 1 && Menu_PID == 1)
			{
				switch(PID)
				{
					case 2:
						kp --;
						break;
					case 3:
						ki --;
						break;
					case 4:
						kd --;
						break;
				}
				OLED_Clear();
				OLED_ShowChar(1 ,15 ,'E');
				if(kp < 0)
					{
						OLED_ShowChar(2 ,12 ,'-');
						OLED_ShowFloat11(2 ,13 ,0 - kp/2);
					}
					else
					{
						OLED_ShowFloat11(2 ,13 ,kp/2);
					}
					if(ki < 0)
					{
						OLED_ShowChar(3 ,12 ,'-');
						OLED_ShowFloat11(3 ,13 ,0 - ki/2);
					}
					else
					{
						OLED_ShowFloat11(3 ,13 ,ki/2);
					}
					if(kd < 0)
					{
						OLED_ShowChar(4 ,12 ,'-');
						OLED_ShowFloat11(4 ,13 ,0 - kd/2);
					}
					else
					{
						OLED_ShowFloat11(4 ,13 ,kd/2);
					}
					OLED_Menu_PID(PID);
			}
		}
		
		if(Key_Check(KEY_2, KEY_SINGLE) || Key_Check(KEY_2, KEY_REPEAT))
		{
			if(Menu_Grade == 1)
			{
				Menu_Num ++;
				if(Menu_Num > 4)
				{
					Menu_Num = 1;
				}
				OLED_Clear();
				OLED_Menu_Father(Menu_Num);
			}
			else if(Menu_Grade == 2)
			{
				if(Menu_Control == 1 && Menu_PID == 0)
				{
					if(!Definite)
					{
						Control ++;
						if(Control > 3)
						{
							Control = 2;
						}
					}
					else
					{
						if(Control == 2)
						{
							LED_speed ++;
							if(LED_speed > 3)
							{
								LED_speed = 1;
							}
						}
						else
						{
							LED_dir ++;
							if(LED_dir > 2)
							{
								LED_dir = 1;
							}
						}
					}
					OLED_Clear();
					if(Definite)
					{
						OLED_ShowChar(1 ,15 ,'E');
					}
					OLED_Menu_LED_Control(Control);
					OLED_ShowNum(2 ,13 ,LED_speed - 1 ,1);
					OLED_ShowNum(3 ,13 ,LED_dir - 1 ,1);
				}
				if(Menu_PID == 1 && Menu_Control == 0)
				{
					if(!Definite)
					{	
						PID ++;
						if(PID > 4)
						{
							PID = 2;
						}
					}
					else
					{
						if(PID == 2)
						{
							kp += 2;
						}
						else if(PID == 3)
						{
							ki += 2;
						}
						else
						{
							kd += 2;
						}
					}
					OLED_Clear();
					if(Definite)
					{
						OLED_ShowChar(1 ,15 ,'E');
					}
					if(kp < 0)
					{
						OLED_ShowChar(2 ,12 ,'-');
						OLED_ShowFloat11(2 ,13 ,0 - kp/2);
					}
					else
					{
						OLED_ShowFloat11(2 ,13 ,kp/2);
					}
					if(ki < 0)
					{
						OLED_ShowChar(3 ,12 ,'-');
						OLED_ShowFloat11(3 ,13 ,0 - ki/2);
					}
					else
					{
						OLED_ShowFloat11(3 ,13 ,ki/2);
					}
					if(kd < 0)
					{
						OLED_ShowChar(4 ,12 ,'-');
						OLED_ShowFloat11(4 ,13 ,0 - kd/2);
					}
					else
					{
						OLED_ShowFloat11(4 ,13 ,kd/2);
					}
					OLED_Menu_PID(PID);
				}
			}
		}
		else if(Key_Check(KEY_3, KEY_SINGLE) || Key_Check(KEY_3, KEY_REPEAT))
		{
			if(Menu_Grade == 1)
			{
				Menu_Num --;
				if(Menu_Num < 1)
				{
					Menu_Num = 4;
				}
				OLED_Clear();
				OLED_Menu_Father(Menu_Num);
			}
			else if(Menu_Grade == 2)
			{
				if(Menu_Control && !Menu_PID)
				{
					if(!Definite)
					{
						Control --;
						if(Control < 2)
						{
							Control = 3;
						}
					}
					else
					{
						if(Control == 2)
						{
							LED_speed --;
							if(LED_speed < 1)
							{
								LED_speed = 3;
							}
						}
						else
						{
							LED_dir --;
							if(LED_dir < 1)
							{
								LED_dir = 2;
							}
						}
					}
					OLED_Clear();
					if(Definite)
					{
						OLED_ShowChar(1 ,15 ,'E');
					}
					OLED_Menu_LED_Control(Control);
					OLED_ShowNum(2 ,13 ,LED_speed - 1 ,1);
					OLED_ShowNum(3 ,13 ,LED_dir - 1 ,1);
				}
				if(Menu_PID && !Menu_Control)
				{
					if(!Definite)
					{
						PID --;
						if(PID < 2)
						{
							PID = 4;
						}
					}
					else
					{
						if(PID == 2)
						{
							kp -= 2;
						}
						else if(PID == 3)
						{
							ki -= 2;
						}
						else
						{
							kd -= 2;
						}
					}
					OLED_Clear();
					if(Definite)
					{
						OLED_ShowChar(1 ,15 ,'E');
					}
					if(kp < 0)
					{
						OLED_ShowChar(2 ,12 ,'-');
						OLED_ShowFloat11(2 ,13 ,0 - kp/2);
					}
					else
					{
						OLED_ShowFloat11(2 ,13 ,kp/2);
					}
					if(ki < 0)
					{
						OLED_ShowChar(3 ,12 ,'-');
						OLED_ShowFloat11(3 ,13 ,0 - ki/2);
					}
					else
					{
						OLED_ShowFloat11(3 ,13 ,ki/2);
					}
					if(kd < 0)
					{
						OLED_ShowChar(4 ,12 ,'-');
						OLED_ShowFloat11(4 ,13 ,0 - kd/2);
					}
					else
					{
						OLED_ShowFloat11(4 ,13 ,kd/2);
					}
					OLED_Menu_PID(PID);
				}
			}
		}
		
		if(Key_Check(KEY_1, KEY_SINGLE))
		{
			if(Menu_Grade == 1)
			{
				Menu_Grade ++;
				switch(Menu_Num)
				{
					case 3:
						OLED_Clear();
						OLED_Menu_Image();
						break;
					case 4:
						OLED_Clear();
						OLED_Menu_Angle();
						break;
					case 1:
						Menu_Control = 1;
						OLED_Clear();
						OLED_Menu_LED_Control(2);
						OLED_ShowNum(2 ,13 ,LED_speed - 1 ,1);
						OLED_ShowNum(3 ,13 ,LED_dir - 1 ,1);
						break;
					case 2:
						Menu_PID = 1;
						OLED_Clear();
						if(kp < 0)
						{
							OLED_ShowChar(2 ,12 ,'-');
							OLED_ShowFloat11(2 ,13 ,0 - kp/2);
						}
						else
						{
							OLED_ShowFloat11(2 ,13 ,kp/2);
						}
						if(ki < 0)
						{
							OLED_ShowChar(3 ,12 ,'-');
							OLED_ShowFloat11(3 ,13 ,0 - ki/2);
						}
						else
						{
							OLED_ShowFloat11(3 ,13 ,ki/2);
						}
						if(kd < 0)
						{
							OLED_ShowChar(4 ,12 ,'-');
							OLED_ShowFloat11(4 ,13 ,0 - kd/2);
						}
						else
						{
							OLED_ShowFloat11(4 ,13 ,kd/2);
						}
						OLED_Menu_PID(2);
						break;
				}
			}
			else if(Menu_Grade == 2)
			{
				if(!Definite)
				{
					OLED_ShowChar(1 ,15 ,'E');
					Definite = 1;
				}
				else
				{
					OLED_ShowChar(1 ,15 ,' ');
					Definite = 0;
				}
			}
		}
		else if(Key_Check(KEY_4, KEY_SINGLE))
		{
			Definite = 0;
			if(Menu_Grade == 2)
			{
				Menu_Grade --;
				PID = 2;
				Control = 2;
				Menu_Control = 0;
				Menu_PID = 0;
				OLED_Clear();
				OLED_Menu_Father(Menu_Num);
			}
		}
	}
}



void TIM2_IRQHandler(void)
	{
		if (TIM_GetITStatus(TIM2 ,TIM_IT_Update) == SET)
		{
			Key_Tick();
			LED_Tick(LED_speed ,LED_dir);
			Encoder_Tick();
			TIM_ClearITPendingBit(TIM2 ,TIM_IT_Update);
		}
	}

	