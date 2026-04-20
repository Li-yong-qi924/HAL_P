#ifndef __FUN_H__
#define __FUN_H__
#include "stdint.h"

extern uint8_t rx_data;
extern uint8_t Rx_Flag ;
extern float Temp_Now;

void Fun_Init(void);
void Key_Press(void);
void Led_Process(void);
void Uart_Process(void);
void Adc_Process(void);

#endif
