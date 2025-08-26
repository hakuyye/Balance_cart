#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include "OLED.h"
#include "string.h"

//char Serial_RxPacket[100];
extern uint8_t rx_buf[2];
extern uint8_t flag_rx;


void Serial_Init()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	
	USART_InitTypeDef USART_InitStruct;
	USART_InitStruct.USART_BaudRate=9600;
	USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode=USART_Mode_Tx|USART_Mode_Rx;
	USART_InitStruct.USART_Parity=USART_Parity_No;
	USART_InitStruct.USART_StopBits=USART_StopBits_1;
	USART_InitStruct.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART3,&USART_InitStruct);
	
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);
	

	
	
	
	USART_Cmd(USART3,ENABLE);
}

void Serial_SendByte(uint8_t Byte)
{
	USART_SendData(USART3,Byte);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE)==RESET);
}
	
void Serial_SendArray(uint8_t *array,uint16_t length)
{
	uint16_t i;
	for(i=0;i<length;i++)
	{
		Serial_SendByte(array[i]);
	}
}

void Serial_SendString(char *String)
{
	uint16_t i;
	for(i=0;i<strlen(String);i++)
		{
			
			Serial_SendByte(String[i]);
		}
		
}

uint32_t Serial_Pow(uint8_t X,uint8_t Y)
{
	uint32_t number=1;
	while(Y--)
	{
		number*=X;
	}
	return number;
}

void Serial_SendNum(uint32_t num,uint16_t len)
{
	uint16_t i;
	for(i=0;i<len;i++)
	{
		Serial_SendByte(num/Serial_Pow(10,len-i-1)%10+'0');
	}
}

// int fputc(int ch,FILE *f)
// {
// 	Serial_SendByte(ch);
// 	return ch;
// }

void Serial_Printf(char *format,...)
{
	char String[100];
	va_list arg;
	va_start(arg,format);
	vsprintf(String,format,arg);
	va_end(arg);
	Serial_SendString(String);
}
//-------------------------------------------------接收数据--中断-----------------------------



// void USART3_IRQHandler(void)
// {
	
	
// 	if(USART_GetITStatus(USART3,USART_IT_RXNE)==SET)//当触发中断时
// 	{
// 		switch(rx_buf[0]){
// 			case 0x01:
// 			break;
// 			case 0x03:
// 			break;
// 			case 0x05:
// 			break;
// 			case 0x07:
// 			break;
// 		}
// 		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
// 	}
// }


void USART3_IRQHandler(void)
{
	if(USART_GetITStatus(USART3,USART_IT_RXNE)==SET)//当触发中断时
	{
		flag_rx=1;
		char RxData=USART_ReceiveData(USART3);//接收数据

		rx_buf[0]=RxData;//指取一个字节
		switch(rx_buf[0]){//0x00STOP
			case 0x01:Serial_SendString((char*)"up");//up
			break;
			case 0x03:Serial_SendString((char*)"right");//right
			break;
			case 0x05:Serial_SendString((char*)"down");//down
			break;
			case 0x07:Serial_SendString((char*)"left");//left
			break;
			case 0x00:Serial_SendString((char*)"stop");//Stop
			break;
		}
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
	}
}

//-------------------------数据包-发送数据---------------------

