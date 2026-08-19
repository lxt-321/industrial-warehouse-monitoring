#include "js01.h"
#include "delay.h"
void JS_Init(void)
{	 
 	GPIO_InitTypeDef  GPIO_InitStructure;
 	
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	 //使能PG端口时钟
	
 	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;				 //PG11端口配置
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 		 //上拉输出
 	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
 	GPIO_Init(GPIOA, &GPIO_InitStructure);				 //初始化IO口
			   
} 
int Read_JS_Data(void)//火焰数据读取函数
{
	 JS;
}

