#include "adc.h"
#include "tds.h"
#include "delay.h"
#include "math.h"
float Get_ya(void)//P1
{
	float adc_temp=0,t=0,volt=0;
	float tr=0;
	adc_temp = Get_Adc1_Average(ADC_Channel_1,10);    //adc采样十次求均值                        
  volt = adc_temp/40.96*3.3;                        //计算传感器实际电压值
	tr = (volt-0.826);
	return tr;
}
float Get_guang(void)  // P2
{
	float adc_temp=0,t=0,volt=0,ppm=0;
	adc_temp = Get_Adc_Average(ADC_Channel_2,10);    //adc采样十次求均值                        
  volt = adc_temp/4096*3.3;                        //计算传感器实际电压值
	ppm = pow((3.4880*volt)/(5-volt),(1.0/0.3203));
	return ppm;
}
float Get_db(void)//P2
{
	float adc_temp=0,t=0,volt=0,ppm=0;
	adc_temp = Get_Adc_Average(ADC_Channel_3,10);    //adc采样十次求均值                        
  volt = adc_temp/4096*3.3;                        //计算传感器实际电压值
	ppm = pow((3.4880*volt)/(5-volt),(1.0/0.3203));
	return ppm;
}