#include "stm32f10x.h" 
#include "PWM.h"

#define PWM_MAX 7200
#define PWM_MIN -7200

void Motor_Init()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);

	GPIO_InitTypeDef Initstruct;
	Initstruct.GPIO_Mode=GPIO_Mode_Out_PP;
	Initstruct.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&Initstruct);
    PWM_Init();
}
//0~7200
void Motor_SetSpeed_left(int16_t Speed)
{
    if(Speed>=0)//正转
    {
        GPIO_ResetBits(GPIOB,GPIO_Pin_12);
        GPIO_SetBits(GPIOB,GPIO_Pin_13);  
        PWM_SetCompare_left(Speed);
    }
    else//反转
    {
        GPIO_SetBits(GPIOB,GPIO_Pin_12);
        GPIO_ResetBits(GPIOB,GPIO_Pin_13);
        PWM_SetCompare_left(-Speed);
    }
}

void Motor_SetSpeed_right(int16_t Speed)
{
    if(Speed>=0)//正转
    {
        GPIO_SetBits(GPIOB,GPIO_Pin_14);
        GPIO_ResetBits(GPIOB,GPIO_Pin_15);
        
        PWM_SetCompare_right(Speed);
    }
    else//反转
    {
        GPIO_ResetBits(GPIOB,GPIO_Pin_14);
        GPIO_SetBits(GPIOB,GPIO_Pin_15);
        PWM_SetCompare_right(-Speed);
    }
}

void Limit(int* motoA,int* motoB)
{
    if((*motoA)>PWM_MAX)(*motoA)=PWM_MAX;
    if((*motoA)<PWM_MIN)(*motoA)=PWM_MIN;
    if((*motoB)>PWM_MAX)(*motoB)=PWM_MAX;
    if((*motoB)<PWM_MIN)(*motoB)=PWM_MIN;
}