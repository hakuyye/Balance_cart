#include "stm32f10x.h"                  // Device header

//extern uint16_t Num;

void SysTick_Init(void)
{
	SysTick_Config(SystemCoreClock/100); //0.01s  SystemCoreClock是72MHz,但是寄存器24位=16777216，一般可以/10
}



// void SysTick_Handler(void)
// {
// 	Speed1 = Encoder_Get_left()/3;
// 	Speed2 = Encoder_Get_right()/3;
// }
