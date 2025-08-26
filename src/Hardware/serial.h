#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>



extern uint8_t rx_buf[];
extern uint8_t flag_rx;

void Serial_Init();
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *array,uint16_t length);
void Serial_SendString(char *String);
void Serial_SendNum(uint32_t num,uint16_t len);
void Serial_Printf(char *format,...);

uint8_t Serial_GetFlag(void);
//uint8_t Serial_GetData(void);

//void Serial_SendPacket(void);

#endif