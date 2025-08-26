#ifndef __MOTOR_H
#define __MOTOR_H


void Motor_Init();
void Motor_SetSpeed_left(int16_t Speed);
void Motor_SetSpeed_right(int16_t Speed);
void Limit(int* motoA,int* motoB);

#endif