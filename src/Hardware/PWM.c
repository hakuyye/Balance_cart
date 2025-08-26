#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1|RCC_APB2Periph_AFIO,ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);


	GPIO_InitTypeDef Initstruct;
	Initstruct.GPIO_Mode=GPIO_Mode_AF_PP;//复用推挽输出，定时器控制引脚
	Initstruct.GPIO_Pin=GPIO_Pin_11|GPIO_Pin_8;
	Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&Initstruct);
	
	TIM_InternalClockConfig(TIM1);//内部时钟配置
	//时基单元设置
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up ;//向上计数
	TIM_TimeBaseInitStruct.TIM_Period=7200-1;//ARR--------周期个数
	TIM_TimeBaseInitStruct.TIM_Prescaler=1-1;//1/72us-------预分频系数
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0x00;
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStruct);
	
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCStructInit(&TIM_OCInitStruct);//初始化
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;//模式选择，PWM1向上计数:CCR<CNT有效电平，CCR>=CNT无效电平
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;//极性配置
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;//输出使能
	TIM_OCInitStruct.TIM_Pulse=0;//CCR的值，脉冲
	TIM_OC4Init(TIM1,&TIM_OCInitStruct);//输出计较配置
	TIM_OC1Init(TIM1,&TIM_OCInitStruct);
	
	TIM_CtrlPWMOutputs(TIM1,ENABLE);//高级定时器专属--MOE主输出使能
	//
	TIM_Cmd(TIM1,ENABLE);
}

void PWM_SetCompare_left(uint16_t compare)
{
	TIM_SetCompare4(TIM1,compare);//设置RCC，通过比较CNT与CCR寄存器值关系，输出电平
}

void PWM_SetCompare_right(uint16_t compare)
{
	TIM_SetCompare1(TIM1,compare);//设置RCC，通过比较CNT与CCR寄存器值关系，输出电平
}
