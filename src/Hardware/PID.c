#include "stm32f10x.h"  
#include "EnCoder.h"
#include "sys.h"
#include "Motor.h"

//传感器数据变量
extern int16_t Encoder_L=0, Encoder_R=0;
extern float pitch=0,roll=0,yaw=0;  
extern short gx=0,gy=0,gz=0;

//闭环控制中间变量
int16_t Vertical_out=0,Velocity_out=0,Turn_out=0,Target_Speed=0,Target_turn=0,MOTO1=0,MOTO2=0;
float Med_Angle=-8.6;//平衡时的，角度值的偏移量

float Vertical_KP=-180,Vertical_KD=-2.04;//-3.4;//(kp:0~1000，kd：0~10)
float Velocity_KP=0.6,Velocity_KI=0.003;//(kp:0~1,Ki=Kp/200)
float Turn_KP=0,Turn_KD=0;

uint8_t stop;

//直立环PD控制器
//输入：目标角度-Med,真实角度-Angel,角速度（角度微分）-gyro_Y
int16_t Vertical(float Med,float Angel,float gY){
    int16_t temp=0;//保存输出结果，给电机
    temp=Vertical_KP*(Angel-Med)+Vertical_KD*gY;
    return temp;
}

//速度环PI控制器
//输入：目标速度-Target、真实速度（左右）-encoder_L,encoder_R
int16_t Velocity(int Target,int16_t encoder_L,int16_t encoder_R){
    static int16_t Err_LowOut_last=0,Encoder_S=0;
    static float a=0.7;
    int16_t Err=0,Err_LowOut=0,temp=0;
    Velocity_KI=Velocity_KP/200;
    //计算偏差
    Err=(encoder_L+encoder_R)-Target;//计算偏差
    //低通滤波
    Err_LowOut=(1-a)*Err+a*Err_LowOut_last;
    Err_LowOut_last=Err_LowOut;
    //积分
    Encoder_S+=Err_LowOut;
    //积分限幅(-20000~20000)
    Encoder_S=Encoder_S>20000?20000:(Encoder_S<(-20000)?(-20000):Encoder_S);
    if(stop==1)Encoder_S=0,stop=0;
    //速度环计算
    temp=Velocity_KP*Err_LowOut+Velocity_KI*Encoder_S;
    return temp;

}

//转向环PD控制
//输入：角速度、角度值
int16_t Turn(float gZ,int Target_turn){
    int16_t temp=0;
    temp=Turn_KP*Target_turn+Turn_KD*gZ;
    return temp;

}

void Control(void){//每个10ms调用一次
     int PWM_out;
     //获取译码器数据
     
    //  Encoder_L=Encoder_Get_left();
    //  Encoder_R=Encoder_Get_right();

    //读取陀螺仪数据
    //mpu_dmp_get_data(&pitch,&roll,&yaw);//读取角度值
    //MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);//读取加速度
    //MPU_Get_Accelerometer(&accx,&accy,&accz);//读取角速度

    //将数据传入PID控制器，计算输出结果，即左右电机转速
    Velocity_out=Velocity(Target_Speed,Encoder_L,Encoder_R);
    Vertical_out=Vertical(Velocity_out+Med_Angle,roll,gx);
    Turn_out=Turn((float)gz,Target_turn);
    PWM_out=Vertical_out;
    MOTO1=PWM_out-Turn_out;
    MOTO2=PWM_out+Turn_out;
    // MOTO1=8.6*200;
    // MOTO2=8.6*200;
   
    if(MOTO1>7200){
        MOTO1=7200;
    }
    if(MOTO1<-7200){
        MOTO1=-7200;
    }
    if(MOTO2>7200){
        MOTO2=7200;
    }
    if(MOTO2<-7200){
        MOTO2=-7200;
    }
    //限幅
    //Limit(&MOTO1,&MOTO2);
    Motor_SetSpeed_left(MOTO1);//0~7200
    Motor_SetSpeed_right(MOTO2);

}

