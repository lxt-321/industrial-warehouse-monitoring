/*
*********************************************************************************************************
*	模块名称：esp8266+AT指令+华为云物联网平台
*	文件名称： HuaweiIOT_at_esp8266.c
*	说明备注：无
*	修改记录：无	
*	版本号     日期          作者     																		说明
*	V1.0       22-8-1      	 funiot.xyz|公众号“IOT趣制作”
*	Copyright by JIA
*********************************************************************************************************
*/
//【步骤1】使用本驱动文件时，请在main.c中添加引用 #include "HuaweiIOT_at_esp8266.h"
//【步骤2】使用本驱动文件时，请将HuaweIOT.h中宏定义的数据进行补齐
//【步骤3】使用本驱动文件时，请将下面变量的声明拷贝至main.c
/*
步骤3拷贝开始↓
*********************************************************************************************************
uint8_t uart1_rec_i=0;
extern uint8_t atok_rec_flag;
char uart1_recdata=0,uart1_recstring[256],sub_string[150],analysis_Str[256];
*********************************************************************************************************
步骤3拷贝截至↑
*/
//【步骤4】使用本驱动文件时，请将下面的USART1_IRQHandler()串口接收中断处理函数拷贝至main.c，系统中断函数无需额外声明
/* 
步骤4拷贝开始↓
// *********************************************************************************************************
// * 函 数 名: USART1_IRQHandler
// * 功能说明: 串口中断1函数：主要完成esp8266模块的通信接收处理
// * 形 参：无
// * 返 回 值: 无
// *********************************************************************************************************

void USART1_IRQHandler(void)                	//串口1中断服务程序
{
	char str_temp[128];
	char request_id[48];
	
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
											if(strcmp(analysis_Str,"led")==0)
											{
															//printf("led set %c\r\n",uart1_recstring[149]);
															
															if(uart1_recstring[149]=='0')
															{
																			//printf("关灯\r\n");
																			LED_TurnOff(3);  
															}
															else if(uart1_recstring[149]=='1')
															{
																			//printf("开灯\r\n");      
																			LED_TurnOn(3);
															} 
															//向云平台完成命令响应
															printf("AT+MQTTPUB=0,\"$oc/devices/%s/sys/commands/response/request_id=%s\",\"\",0,0\r\n",HUAWEI_MQTT_DeviceID,request_id);
															
															memset(analysis_Str,0,sizeof(analysis_Str));//清空缓存区  		
															memset(str_temp,0,sizeof(str_temp));				//清空缓存区  																	
											}        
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
步骤4拷贝截至↑
*/

///////////////////////////////////////////////////////////
/*头文件包含区*/
#include "HuaweiIOT_at_esp8266.h"
#include "string.h"
#include "delay.h"
#include "usart.h"

///////////////////////////////////////////////////////////
/*宏定义区*/

///////////////////////////////////////////////////////////
/*外部变量声明区*/
uint8_t atok_rec_flag;
///////////////////////////////////////////////////////////
/*函数声明区*/

///////////////////////////////////////////////////////////
/*函数实体区*/

/**********************************************************************************************************
* 函 数 名: HuaweiIot_init
* 功能说明: 华为云物联网平台初始化
* 形 参：无
* 返 回 值: 无
**********************************************************************************************************/
void HuaweiIot_init(void)
{
    uint8_t i=0;
	
		char str_temp[256];	//虽然在实际使用时str_temp最大不超100，但是测试时发现char str_temp[128]时程序会卡死
												//经过景哥和强哥帮助，将其改为char str_temp[256]时可以正常运行，或者将其定义为全局变量
												//初步分析为作用域不同导致分配栈空间不同，具体原因待日后分析。—贾工留坑-2023.3.10.1
	
		delay_ms(1000);			//等待模块上电稳定

    for(i=0;i<10;i++)
    {
        if(atok_rec_flag==1)
        {
            AT_write("AT");					//AT测试
            printf("AT+RST\r\n");		//重启设备
            delay_ms(2000);					//等待设备重启
            AT_write("AT");					//AT测试
            AT_write("AT+CWMODE=1");//设置模块为STA模式
					
						sprintf(str_temp,"AT+CWJAP=\"%s\",\"%s\"",WIFI_SSID,WIFI_PWD);	//连接WiFi
            AT_write(str_temp);
					
						sprintf(str_temp,"AT+MQTTUSERCFG=0,1,\"NULL\",\"%s\",\"%s\",0,0,\"\"",HUAWEI_MQTT_USERNAME,HUAWEI_MQTT_PASSWORD);//设置MQTT的登陆用户名与密码
            AT_write(str_temp);
					
						sprintf(str_temp,"AT+MQTTCLIENTID=0,\"%s\"",HUAWEI_MQTT_ClientID);//设置MQTT的ClientID
            AT_write(str_temp);
					
						sprintf(str_temp,"AT+MQTTCONN=0,\"%s\",%s,1",HUAWEI_MQTT_ADDRESS,HUAWEI_MQTT_PORT);//设置MQTT接入地址与端口号
						AT_write(str_temp);
					
						sprintf(str_temp,"AT+MQTTSUB=0,\"$oc/devices/%s/sys/properties/report\",1",HUAWEI_MQTT_DeviceID);	//订阅设备属性上报的主题
						AT_write(str_temp);
						
						sprintf(str_temp,"AT+MQTTSUB=0,\"$oc/devices/%s/sys/commands/#\",1",HUAWEI_MQTT_DeviceID);//订阅设备命令接收的主题
            AT_write(str_temp);
						
						sprintf(str_temp,"AT+MQTTSUB=0,\"$oc/devices/%s/sys/commands/response/#\",1",HUAWEI_MQTT_DeviceID);//订阅设备命令响应的主题
            AT_write(str_temp);
            break;
        }    
        else
        {
						if(i==9)
						{
							printf("Connected ESP01s Fail!\r\n");	//连接超时
							break;
						}
						else 
						{
							printf("AT\r\n");
							delay_ms(1000);
						}
						
        }            
    }
}
/**********************************************************************************************************
* 函 数 名: AT_write
* 功能说明: AT指令发送
* 形 参：无
* 返 回 值: 无
**********************************************************************************************************/
void AT_write(char atstring[512])//阻塞等待OK
{
		atok_rec_flag=0;
    printf("%s\r\n",atstring);
		while(1)
		{
			if(atok_rec_flag==1)	//接收到OK后串口中断会将atok_rec_flag置1
			{
				atok_rec_flag=0;
				break;
			}
			else 
				delay_ms(50);
		}	
}
/**********************************************************************************************************
* 函 数 名: HuaweiIot_publish
* 功能说明: 华为云设备属性上报
* 形 参：char * att,属性名；uint16_t data：属性值
* 返 回 值: 无
**********************************************************************************************************/
void HuaweiIot_DevDate_publish(char *att,uint16_t data)
{
	printf("AT+MQTTPUB=0,\"$oc/devices/%s/sys/properties/report\",\"{\\\"services\\\":[{\\\"service_id\\\":\\\"%s\\\"\\,\\\"properties\\\":{\\\"%s\\\": %d}}]}\",0,0\r\n",HUAWEI_MQTT_DeviceID,HUAWEI_MQTT_ServiceID,att,data);
}

///////////////////////////////////////////////////////////
