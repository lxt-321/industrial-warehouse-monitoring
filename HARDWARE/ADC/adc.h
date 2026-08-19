#ifndef __ADC_H
#define __ADC_H	
#include "stm32f10x.h"


void Adc_Init(void);
void Adc1_Init(void);
void Adc2_Init(void);
uint16_t AD_GetValue(void);
uint16_t AD1_GetValue(void);
uint16_t AD2_GetValue(void);
uint16_t GetHumidity(int times);
uint16_t GetHumidity1(int times);
uint16_t GetHumidity2(int times);
u16  Get_Adc(u8 ch); 
u16  Get_Adc1(u8 ch);
u16  Get_Adc2(u8 ch);
u16 Get_Adc_Average(u8 ch,u8 times); 
u16 Get_Adc1_Average(u8 ch,u8 times); 
u16 Get_Adc2_Average(u8 ch,u8 times); 
#endif 
