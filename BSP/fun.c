#include "fun.h"
#include "adc.h"
#include "usart.h"
#include "gpio.h"
#include "stdio.h"
#include "cmsis_os.h"
typedef enum
{
  AUTO = 0U,
  AUTO_NO,
	MAN
} Work_State;
Work_State Work_Now = AUTO_NO;

uint8_t rx_data = 0;
uint8_t Rx_Flag = 0;
float Temp_Now = 30.0;

int fputc(int ch,FILE *f)
{
 uint8_t tem = (uint8_t)ch;
 
 if(HAL_UART_Transmit(&huart1, &tem, 1, HAL_MAX_DELAY) == HAL_OK)
 {
  return ch;
 }
 else
 {
  return EOF;
 }
}

void Fun_Init(void)
{
	HAL_ADC_Start(&hadc1);
	HAL_UART_Receive_IT(&huart1, &rx_data,1);
}

void Key_Press(void)
{
//	printf("Key Time:%d",HAL_GetTick());
	if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
	{
		osDelay(20);
	  if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
		{
			Work_Now++;
			if(Work_Now > MAN){Work_Now = AUTO;}	
			
		}
		while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET);
	}
}

void Led_Process(void)
{
	if(Work_Now == AUTO)
	{
	 HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET); 
	 HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2);
	 
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
 if(huart ->Instance  == USART1)
 {
	if(HAL_UART_Receive_IT(&huart1, &rx_data, 1) == HAL_OK)
	 {
		 Rx_Flag = 1;
	 }
 }
 __HAL_UART_CLEAR_FEFLAG(&huart1);
}

void Uart_Process(void)
{
//	printf("Uart Time:%d",HAL_GetTick());
//	if(Rx_Flag == 1)
//	{
//	 Rx_Flag = 0;
//	}
	if(Work_Now == AUTO_NO)
	{
	 HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	}
}


void Adc_Process(void)
{
//	float Ad_V = 0;
//	Ad_V = 3.3*HAL_ADC_GetValue(&hadc1)/4096;
//	Temp_Now = 	80*Ad_V/2.7 - 80/9;
//	printf("Adc Time:%d",HAL_GetTick());
	if(Work_Now == MAN)
	{
	 HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6);
	}
}
