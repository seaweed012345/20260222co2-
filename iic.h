#ifndef _AHT20_DEMO_
#define _AHT20_DEMO_

#include "stm32g0xx.h"  
#include "delay.h"


#define IIC_delay delay_us(20)




typedef struct
{
  uint16_t SDA_PIN;        
	uint16_t SCL_PIN;
	GPIO_TypeDef * SDA_PORT;
	GPIO_TypeDef * SCL_PORT;
} ComTypeDef;








void COM_Config(void);

void SDA_Pin_Output_High(ComTypeDef IIC_COM);   //将SDA配置为开漏输出 ，并设置为高电平

void SDA_Pin_Output_Low(ComTypeDef IIC_COM);  //将SDA配置为开漏输出  并设置为低电平

void SDA_Pin_INPUT(ComTypeDef IIC_COM);  //SDA配置为浮空输入

void SCL_Pin_Output_High(ComTypeDef IIC_COM); //SCL输出高电平

void SCL_Pin_Output_Low(ComTypeDef IIC_COM); //SCL输出低电平

void Init_IIC_Sensor_Port(ComTypeDef IIC_COM); //初始化IIC接口,输出为高电平

void IIC_Start(ComTypeDef IIC_COM);		 //IIC主机发送START信号

void IIC_WR_Byte(uint8_t Byte,ComTypeDef IIC_COM); //IIC写一个字节

uint8_t IIC_RD_Byte(ComTypeDef IIC_COM);//IIC读取一个字节

uint8_t Receive_ACK(ComTypeDef IIC_COM);   //接收ACK

void Send_ACK(ComTypeDef IIC_COM);		  //主机回复ACK信号

void Send_NOT_ACK(ComTypeDef IIC_COM);	//主机不回复ACK

void IIC_Stop(ComTypeDef IIC_COM);	  //一条协议结束

u8 Calc_CRC8(u8 *dat, u8 Num);





#endif

