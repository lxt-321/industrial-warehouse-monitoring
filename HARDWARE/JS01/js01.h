#ifndef __JS01_H
#define __JS01_H 
#include "sys.h" 
#include "stm32f10x.h"


#define JS GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)

void JS_Init(void);
int Read_JS_Data(void);


#endif

















