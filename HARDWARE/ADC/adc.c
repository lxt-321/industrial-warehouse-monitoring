 #include "adc.h"
 #include "delay.h"
		   
//初始化ADC
//这里我们仅以规则通道为例
//我们默认将开启通道0~3																	   
void  Adc_Init(void)
{ 	
  
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);		// 开启ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		// 开启GPIOB时钟
    
    // GPIO初始化结构体
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;				// 配置为模拟输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;					// 指定引脚为GPIO_Pin_0
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			// 设置IO口速度为50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);						// 初始化GPIOB
    
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);												// 设置ADC时钟分频为PCLK2/6
    ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 1, ADC_SampleTime_239Cycles5);	// ADC通道配置
	
    // ADC初始化结构体
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	// 设置转换触发模式为不使用外部触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				// 设置数据对齐方式为右对齐
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					// 设置工作模式为独立模式
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;					// 开启连续转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;						// 关闭扫描模式
    ADC_InitStructure.ADC_NbrOfChannel = 1;								// 设置转换的通道数目为1
    ADC_Init(ADC1, &ADC_InitStructure);									// 初始化ADC1
	
    
    ADC_Cmd(ADC1, ENABLE);									// 开启ADC电源
    
    ADC_ResetCalibration(ADC1);								// 复位校准
    while (ADC_GetResetCalibrationStatus(ADC1));			// 等待ADC复位校准完成
    
    ADC_StartCalibration(ADC1);								// 开始校准
    while (ADC_GetCalibrationStatus(ADC1));					// 等待ADC校准完成
	
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);					// 启动软件转换
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	// 等待转换完成


}				  			  
void  Adc1_Init(void)
{ 	
  
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2, ENABLE);		// 开启ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		// 开启GPIOB时钟
    
    // GPIO初始化结构体
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;				// 配置为模拟输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;					// 指定引脚为GPIO_Pin_0
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			// 设置IO口速度为50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);						// 初始化GPIOB
    
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);												// 设置ADC时钟分频为PCLK2/6
    ADC_RegularChannelConfig(ADC2, ADC_Channel_3, 1, ADC_SampleTime_239Cycles5);	// ADC通道配置
	
    // ADC初始化结构体
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	// 设置转换触发模式为不使用外部触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				// 设置数据对齐方式为右对齐
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					// 设置工作模式为独立模式
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;					// 开启连续转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;						// 关闭扫描模式
    ADC_InitStructure.ADC_NbrOfChannel = 1;								// 设置转换的通道数目为1
    ADC_Init(ADC2, &ADC_InitStructure);									// 初始化ADC1
	
    
    ADC_Cmd(ADC2, ENABLE);									// 开启ADC电源
    
    ADC_ResetCalibration(ADC2);								// 复位校准
    while (ADC_GetResetCalibrationStatus(ADC2));			// 等待ADC复位校准完成
    
    ADC_StartCalibration(ADC2);								// 开始校准
    while (ADC_GetCalibrationStatus(ADC2));					// 等待ADC校准完成
	
    ADC_SoftwareStartConvCmd(ADC2, ENABLE);					// 启动软件转换
    while (ADC_GetFlagStatus(ADC2, ADC_FLAG_EOC) == RESET);	// 等待转换完成


}				  
void  Adc2_Init(void)
{ 	
  
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3, ENABLE);		// 开启ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		// 开启GPIOB时钟
    
    // GPIO初始化结构体
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;				// 配置为模拟输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;					// 指定引脚为GPIO_Pin_0
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			// 设置IO口速度为50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);						// 初始化GPIOB
    
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);												// 设置ADC时钟分频为PCLK2/6
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_239Cycles5);	// ADC通道配置
	
    // ADC初始化结构体
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	// 设置转换触发模式为不使用外部触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				// 设置数据对齐方式为右对齐
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					// 设置工作模式为独立模式
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;					// 开启连续转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;						// 关闭扫描模式
    ADC_InitStructure.ADC_NbrOfChannel = 1;								// 设置转换的通道数目为1
    ADC_Init(ADC1, &ADC_InitStructure);									// 初始化ADC1
	
    
    ADC_Cmd(ADC1, ENABLE);									// 开启ADC电源
    
    ADC_ResetCalibration(ADC1);								// 复位校准
    while (ADC_GetResetCalibrationStatus(ADC1));			// 等待ADC复位校准完成
    
    ADC_StartCalibration(ADC1);								// 开始校准
    while (ADC_GetCalibrationStatus(ADC1));					// 等待ADC校准完成
	
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);					// 启动软件转换
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	// 等待转换完成


}				  

uint16_t AD_GetValue(void)
{
    return ADC_GetConversionValue(ADC2); // 返回转换结果
}

uint16_t AD1_GetValue(void)
{
    return ADC_GetConversionValue(ADC1); // 返回转换结果
}

uint16_t GetHumidity(int times)
{
    uint32_t H_all = 0;
    float H_arg = 0;
    uint8_t t;
 
    // 进行多次ADC转换并累加
    for (t = 0; t < times; t++) {
        H_all += AD_GetValue();
        delay_ms(1); // 延时1毫秒
    }
    // 计算平均值
    H_arg = (H_all / times);
    // 根据转换公式计算湿度值
    uint16_t data = (4095 - H_arg) / 3292 * 100;
    // 确保湿度值在合理范围内（0~100）
    data = data > 100 ? 100 : (data < 0 ? 0 : data);
    return data;
}
uint16_t GetHumidity1(int times)
{
    uint32_t H_all = 0;
    float H_arg = 0;
    uint8_t t;
 
    // 进行多次ADC转换并累加
    for (t = 0; t < times; t++) {
        H_all += AD1_GetValue();
        delay_ms(1); // 延时1毫秒
    }
    // 计算平均值
    H_arg = (H_all / times);
    // 根据转换公式计算湿度值
    uint16_t data = (4095 - H_arg) / 3292 * 100;
    // 确保湿度值在合理范围内（0~100）
    data = data > 100 ? 100 : (data < 0 ? 0 : data);
    return data;
}



//获得ADC值
//ch:通道值 0~3
u16 Get_Adc(u8 ch)   
{
  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			    
  
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}


u16 Get_Adc1(u8 ch)   
{
  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC2, ch, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			    
  
	ADC_SoftwareStartConvCmd(ADC2, ENABLE);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC2, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC2);	//返回最近一次ADC1规则组的转换结果
}




u16 Get_Adc_Average(u8 ch,u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=Get_Adc(ch);
		delay_ms(5);
	}
	return temp_val/times;
} 	 







u16 Get_Adc1_Average(u8 ch,u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=Get_Adc1(ch);
		delay_ms(5);
	}
	return temp_val/times;
} 	 

























