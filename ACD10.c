#include "ACD10.h"
#include "iic.h"

extern	u32 CO2Data;


u32 ACD10_Read_Data(ComTypeDef IIC_COM)
{
	u8 Byte[6],CRC_Byte[3];
	
	
	Init_IIC_Sensor_Port(IIC_COM);
	
	
	IIC_Start(IIC_COM);
	IIC_WR_Byte(0x54,IIC_COM);
	if(Receive_ACK(IIC_COM)==1)return 1;
	IIC_WR_Byte(0x03,IIC_COM);
	if(Receive_ACK(IIC_COM)==1)return 1;
	IIC_WR_Byte(0x00,IIC_COM);
	if(Receive_ACK(IIC_COM)==1)return 1;
	IIC_Stop(IIC_COM);
	
	HAL_Delay(1);
	
	IIC_Start(IIC_COM);
	IIC_WR_Byte(0x55,IIC_COM);
	if(Receive_ACK(IIC_COM)==1)return 1;
	Byte[0]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	Byte[1]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	CRC_Byte[0]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	Byte[2]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	Byte[3]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	CRC_Byte[1]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	Byte[4]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	Byte[5]=IIC_RD_Byte(IIC_COM);
	Send_ACK(IIC_COM);
	CRC_Byte[2]=IIC_RD_Byte(IIC_COM);
	Send_NOT_ACK(IIC_COM);
	IIC_Stop(IIC_COM);
	
	if((Calc_CRC8(Byte,2)!=CRC_Byte[0])||(Calc_CRC8(Byte+2,2)!=CRC_Byte[1])||(Calc_CRC8(Byte+4,2)!=CRC_Byte[2]))
	return 2;//CRCÐ£Ñé³ö´í
	
	CO2Data=(CO2Data|Byte[0])<<8;
	CO2Data=(CO2Data|Byte[1])<<8;
	CO2Data=(CO2Data|Byte[2])<<8;
	CO2Data=(CO2Data|Byte[3]);
	
	return 0;
	
	
	
}





