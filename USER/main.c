#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "oled.h"
#include "dht11.h"
#include "led.h"
#include "js01.h"
#include "stm32f10x.h"
#include "tds.h"
#include "adc.h"
#include "HuaweiIOT_at_esp8266.h"

///////////////////////////////////////////////////////////
/*宏定义区*/
	char str_temp[];
	char request_id[48];
///////////////////////////////////////////////////////////
/*外部变量声明区*/
//下面变量声明可以从HuaweiIOT_at_esp8266.c文件的【步骤3】提示中复制
uint8_t uart1_rec_i=0;
extern uint8_t atok_rec_flag;
char uart1_recdata=0,uart1_recstring[256],sub_string[150],analysis_Str[256];
int temp=0,hum = 0,hy=0,flag,co,co1,light;
u8 DHT11_Temp,DHT11_Hum;		//温湿度
/*函数声明区*/


int main(void)
{	
	int light;
	
		delay_init();
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);						//设置中断优先级分组为组2：2位抢占优先级，2位响应优先级
	  LED1_Init();
	GPIO_SetBits(GPIOC,GPIO_Pin_13);      //IO控制 
		uart_init(115200);	//串口初始化-连接ESP8266(ESP01S)
		  Adc_Init();
		 Adc1_Init();
			DHT11_Init();
  	LED_Init();					//LED初始化-用于华为云物联网平台的控制
		OLED_Init();			//初始化OLED  
		OLED_Clear();
	JS_Init();
		OLED_ShowString(0,1,"Temp:",8);
		OLED_ShowString(0,3,"Mode:",8);
		OLED_ShowString(0,5,"smog:",8);
		OLED_ShowString(0,7,"light:",8);
		HuaweiIot_init();		//华为云物联网平台初始化
  while(1)
  {		
		hy = Read_JS_Data();
		light=50-Get_db();
		DHT11_Read_Data(&DHT11_Temp,&DHT11_Hum);
		temp=DHT11_Temp;
		hum=DHT11_Hum;
		co1=Get_guang();
		co = 68-co1;
		HuaweiIot_DevDate_publish("temp",5);
		delay_ms(200);	
		HuaweiIot_DevDate_publish("humi",hum);
		delay_ms(200);
		HuaweiIot_DevDate_publish("co2",co);
		delay_ms(200);	
		HuaweiIot_DevDate_publish("light",light);
		delay_ms(200);	
		if(co>=20||hy == 1)
		{
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);      //IO控制 
		}	else if(co>=20||hy == 0)
			{
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);      //IO控制 
			}
			else if(co<20||hy == 1)
			{
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);      //IO控制 
			}
			else if(co<20||hy == 0)
			{
		GPIO_SetBits(GPIOC,GPIO_Pin_13);      //IO控制 
			}
		OLED_Clear();
			OLED_ShowString(0,1,"Temp:",8);
			OLED_ShowNum(40,0,temp,3,16);
			delay_ms(10);
			OLED_ShowString(0,3,"Mode:",8);
			delay_ms(10);
			OLED_ShowNum(40,2,hum,3,16);
		  delay_ms(10);
			OLED_ShowString(0,5,"smog:",8);
	  	OLED_ShowNum(40,4,co,3,16);
			OLED_ShowString(0,7,"light:",8);
			OLED_ShowNum(40,6,light,3,16);
		delay_ms(500);
}
}





//下面串口1接收中断函数可以从HuaweiIOT_at_esp8266.c文件的【步骤4】提示中复制
/*
*********************************************************************************************************
* 函 数 名: USART1_IRQHandler
* 功能说明: 串口中断1函数：主要完成esp8266模块的通信（定位数据获取解析、等待OK） 
* 形 参：无
* 返 回 值: 无
*********************************************************************************************************
*/
void USART1_IRQHandler(void)                	//串口1中断服务程序
{

	
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)  	//接收中断
	{
			USART_ClearITPendingBit(USART1,USART_IT_RXNE); 			//清除中断标志
			uart1_recdata =USART_ReceiveData(USART1);						//读取接收到的数据
			if(uart1_recdata!='\n')
			{				 
				//防止第一个接收为空格
				if((uart1_rec_i==0)&&(uart1_recdata==' '))
				{
					//测试发现在接收MQTT服务器下发的命令时，有时接收的数据第一位为空格
					//通过上述判断方式可以解决，触发原因暂时不明，贾工留坑-2022.9.3.1
				}
				else
				{
					uart1_recstring[uart1_rec_i]=uart1_recdata;
					//printf("%c",uart1_recstring[uart1_rec_i]);		//调试时开启
					uart1_rec_i++;	//统计接收字符数量
				}
			}
			else
			{
				//printf("Rec Over,uart1_rec_i=%d，data=%s\r\n",uart1_rec_i,uart1_recstring);//调试时开启，用于检查接收数据内容
				if(uart1_rec_i>=2)
				{
					strncpy(sub_string,uart1_recstring,2);	//截取前两位
					if(strcmp(sub_string,"OK")==0)
					{
						atok_rec_flag=1;
						//printf("Get Ok\r\n");//调试时开启，用于确定是否接收到"ok"
					}
					
					strncpy(sub_string,uart1_recstring,5);
					if(strcmp(sub_string,"ready")==0)
					{ 
						atok_rec_flag=1;
						//printf("Get ready\r\n");//调试时开启,用于确定是否接收到“ready”
					}
					
					strncpy(sub_string,uart1_recstring,5);
					if(strcmp(sub_string,"ERROR")==0)
					{
						atok_rec_flag=0;
						//printf("Get ERROR\r\n");//调试时开启,用于确定是否接收到“ERROR”
					}
					//我的接收数据长度为201，下面采用JSON字符串硬解析的方式，具体下标请根据自己实际接收的参数处理
					//+MQTTSUBRECV:0,"$oc/devices/61fb2d7fde9933029funiot_esp8266_test01/sys/commands/request_id=4152fb5d-e5ae-4b89-b39d-283ba59cf033",68,{"paras":{"led":1},"service_id":"Dev_data","command_name":"Control"}
          if(uart1_rec_i>=200)
					{
						strncpy(analysis_Str, uart1_recstring, 12);							//提取出“+MQTTSUBRECV”
						if(strcmp(analysis_Str,"+MQTTSUBRECV")==0)
            {
							memset(analysis_Str,0,sizeof(analysis_Str));					//清空缓存区
							//printf("MQTT命令接收头正确\r\n");
							strncpy(request_id, uart1_recstring+92, 36);     			//提取出request_id
							//printf("request_id=%s\r\n",request_id);
							strncpy(analysis_Str, uart1_recstring+135, 5);    		//提取出"paras"
							//printf("paras=%s\r\n",analysis_Str);
							if(strcmp(analysis_Str,"paras")==0)        						//有效参数体
							{
											memset(analysis_Str,0,sizeof(analysis_Str));	//清空缓存区
											strncpy(analysis_Str, uart1_recstring+144,3);	//提取出"led"
											//printf("att is %s\r\n",analysis_Str);
//											if(strcmp(analysis_Str,"led")==0)
//											{
//															//printf("led set %c\r\n",uart1_recstring[149]);
//															
//															if(uart1_recstring[149]=='0')
//															{
//																			//printf("关灯\r\n");
//																			//LED_TurnOff(3);  
//															}
//															else if(uart1_recstring[149]=='1')
//															{
//																			//printf("开灯\r\n");      
//																			//LED_TurnOn(3);
//															} 
//															//向云平台完成命令响应
//															printf("AT+MQTTPUB=0,\"$oc/devices/%s/sys/commands/response/request_id=%s\",\"\",0,0\r\n",HUAWEI_MQTT_DeviceID,request_id);
//															
//															memset(analysis_Str,0,sizeof(analysis_Str));//清空缓存区  		
//															memset(str_temp,0,sizeof(str_temp));				//清空缓存区  																	
//											}        
							}
						}
						
					}
				}
				uart1_rec_i=0;
				memset(uart1_recstring,0,sizeof(uart1_recstring));//清空uart1_recstring字符串
				memset(sub_string,0,sizeof(sub_string));					//清空sub_string字符串				
			}				
	 } 	
}





