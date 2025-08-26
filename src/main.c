#include "stm32f10x.h"                  // Device header
#include "sys.h"
#include "stdio.h"   //标准输入输出函数库
#include "OLED.h"
#include "senser.h"
#include "Motor.h"
#include "Encoder.h"
#include "SysTick.h"
#include "serial.h"
#include "math.h"
#include "INT.h"


float pitch,roll,yaw;
extern short gx,gy,gz;

uint8_t display_buf[20];//显示缓冲区
extern uint16_t distance,count;
extern int16_t Encoder_L,Encoder_R;
int16_t Speed1,Speed2;
extern uint8_t rx_buf[100];
extern uint8_t flag_rx=0;

int main(void)
{
	OLED_Init();
	
	
	Serial_Init();
	
	MPU_Init();//前
	mpu_dmp_init();//后
	Encoder_Init();
	Init_Senser();//测距超声波
	Motor_Init();//电机

	Int_Init();
	SysTick_Init();//译码器定时

	NVIC_Config();//MPU ,uart---还未配置
	
	Motor_SetSpeed_left(0);
	Motor_SetSpeed_right(0);

	

	while(1)
	{
		
		
		 
	mpu_dmp_get_data(&pitch,&roll,&yaw);//读取角度值
    MPU_Get_Gyroscope(&gx,&gy,&gz);//读取加速度
    //MPU_Get_Accelerometer(&accx,&accy,&accz);//读取角速度
		//MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);

		int x=abs((int)(roll*100)%100);
		sprintf((char*)display_buf,"roll:  %d.%d  ",(int)roll,x);//平衡
		OLED_ShowString(1,1,(char*)display_buf);

		 //Serial_SendString((char*)display_buf);
		 getDistance();
		// sprintf((char*)display_buf,"distance:  %d ",distance);
		// OLED_ShowString(4,1,(char*)display_buf);

			// if(flag_rx==1){
			// 	Serial_SendString((char*)rx_buf);
			// 	flag_rx=0;
			// }
			
		Encoder_L=Speed1;
		Encoder_R=Speed2;
		sprintf((char*)display_buf,"encoder_L:  %d ",Speed1);//平衡
		OLED_ShowString(2,1,(char*)display_buf);
		sprintf((char*)display_buf,"encoder_R:  %d ",Speed2);
		OLED_ShowString(3,1,(char*)display_buf);
	

    

	 }
}


void SysTick_Handler(void)
{
	Speed1 = -Encoder_Get_left();
	Speed2 = Encoder_Get_right();
}











// #include "OLED.h"
// #include "sys.h"
// #include "senser.h"
// #include "Encoder.h"
// #include "Init.h"
// #include "Motor.h"

// int16_t Speed1=0,Speed2=0;

// uint16_t distance;

// int main()
// {
// 	OLED_Init();
// 	OLED_Clear();
// 	 Init();	
	
// 	 MPU_Init();//前===============================无
// 	 mpu_dmp_init();//后=======================无
// 	OLED_ShowString(1,1,"Init Sucess");

// 	Motor_SetSpeed_left(10);
//     Motor_SetSpeed_right(10);
// 	delay_ms(1000);
// 	OLED_Clear();

// 	while(1)
// 	{
// 	// OLED_ShowSignedNum(1,1,Encoder_Get_left(),4);
// 	// OLED_ShowSignedNum(2,1,Encoder_Get_right(),4);
// 	// OLED_ShowNum(3,1,roll,4);
// 	// getDistance();
// 	// OLED_ShowNum(4,1,distance,4);


// 	}
// }

// void SysTick_Handler(void)
// {
// 	Speed1 = Encoder_Get_left()/3;
// 	Speed2 = Encoder_Get_right()/3;
// }


// void EXTI9_5_IRQHandler(){
//     if(EXTI_GetITStatus(EXTI_Line5)==SET)//当进入中断
// 	{
// 		Control();
// 		EXTI_ClearITPendingBit(EXTI_Line0);//中断清除
// 	}
// }