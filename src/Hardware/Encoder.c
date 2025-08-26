#include "stm32f10x.h"
#include "OLED.h"
void Encoder_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);

    GPIO_InitTypeDef Initstruct;
    Initstruct.GPIO_Mode=GPIO_Mode_IPU;
    Initstruct.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
    Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&Initstruct);

    Initstruct.GPIO_Mode=GPIO_Mode_IPU;
    Initstruct.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
    Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&Initstruct);

   //编码器相当于一个时钟

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;
    TIM_TimeBaseInitStruct.TIM_Period=65536-1;//最大计数值N
    TIM_TimeBaseInitStruct.TIM_Prescaler=1-1;//不分频
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
    TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;
    TIM_TimeBaseInitStruct.TIM_Period=65536-1;//最大计数值N
    TIM_TimeBaseInitStruct.TIM_Prescaler=1-1;//不分频
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStruct);

    TIM_ICInitTypeDef TIM_ICInitStruct;
    TIM_ICStructInit(&TIM_ICInitStruct);
    TIM_ICInitStruct.TIM_Channel=TIM_Channel_1;//通道1
    TIM_ICInitStruct.TIM_ICFilter=0xF;//滤波
    //TIM_ICInitStruct.TIM_ICPolarity=TIM_ICPolarity_Rising;//高低电平极性不反转
    TIM_ICStructInit(&TIM_ICInitStruct);
    TIM_ICInitStruct.TIM_Channel=TIM_Channel_2;//通道2
    TIM_ICInitStruct.TIM_ICFilter=0xF;//滤波
    //TIM_ICInitStruct.TIM_ICPolarity=TIM_ICPolarity_Rising;//高低电平极性不反转
    TIM_ICInit(TIM2,&TIM_ICInitStruct);

    TIM_ICInitStruct.TIM_Channel=TIM_Channel_1;//通道1
    TIM_ICInitStruct.TIM_ICFilter=0xF;//滤波
    //TIM_ICInitStruct.TIM_ICPolarity=TIM_ICPolarity_Rising;//高低电平极性不反转
    TIM_ICStructInit(&TIM_ICInitStruct);
    TIM_ICInitStruct.TIM_Channel=TIM_Channel_2;//通道2
    TIM_ICInitStruct.TIM_ICFilter=0xF;//滤波
    //TIM_ICInitStruct.TIM_ICPolarity=TIM_ICPolarity_Rising;//高低电平极性不反转
    TIM_ICInit(TIM4,&TIM_ICInitStruct);

    TIM_EncoderInterfaceConfig(TIM2,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);//极性不反转
    TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);//极性不反转
    TIM_SetCounter(TIM2,0);
    TIM_SetCounter(TIM4,0);
    TIM_Cmd(TIM2,ENABLE);
    TIM_Cmd(TIM4,ENABLE);

}

int16_t Encoder_Get_left(void)
{
    int16_t temp;
    temp=(short)TIM_GetCounter(TIM2);
    TIM_SetCounter(TIM2,0);
    return temp;
}

int16_t Encoder_Get_right(void)
{
    int16_t temp;
    temp=(short)TIM_GetCounter(TIM4);
    TIM_SetCounter(TIM4,0);
    return temp;
}