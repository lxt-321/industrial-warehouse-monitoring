/*
*********************************************************************************************************
*	模块名称： esp8266+AT指令+华为云物联网平台
*	文件名称： HuaweiIOT_at_esp8266.h
*	说明备注：无
*	修改记录：无
*	版本号     日期          作者     						说明
*	V1.0       22-8-1      	funiot.xyz|公众号“IOT趣制作”  
*	Copyright by JIA
*********************************************************************************************************
*/
#ifndef __HUAWEIIOT_H
#define __HUAWEIIOT_H

///////////////////////////////////////////////////////////
/*头文件包含区*/
#include "sys.h"
///////////////////////////////////////////////////////////
/*宏定义区*/
//使用时请在这里补全相关信息
#define WIFI_SSID									"bishe"
#define WIFI_PWD									"12345678"
#define HUAWEI_MQTT_USERNAME			"69e60be27f2e6c302f68f3ee_warehouse"
#define HUAWEI_MQTT_PASSWORD			"9bf14dd0126b9f92acb1a830f98d47b299f9cad90ebcf65ad6ab7dafc94ac1be"
#define HUAWEI_MQTT_ClientID			"69e60be27f2e6c302f68f3ee_warehouse_0_0_2026050313"
#define HUAWEI_MQTT_ADDRESS				"a5c910e06b.st1.iotda-device.cn-north-4.myhuaweicloud.com"
#define HUAWEI_MQTT_PORT					"1883"
#define HUAWEI_MQTT_DeviceID			"69e60be27f2e6c302f68f3ee_warehouse"
#define HUAWEI_MQTT_ServiceID			"warehouse"
///////////////////////////////////////////////////////////
/*外部变量声明区*/

///////////////////////////////////////////////////////////
/*函数声明区*/
void AT_write(char atstring[512]);//阻塞等待OK
void HuaweiIot_init(void);
void HuaweiIot_DevDate_publish(char * att,uint16_t data);
///////////////////////////////////////////////////////////
#endif
