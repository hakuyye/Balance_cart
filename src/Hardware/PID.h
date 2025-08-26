#ifndef __PID_H__
#define __PID_H__

extern int16_t Encoder_L, Encoder_R;
extern float pitch,roll,yaw;  
extern short gx,gy,gz;

void Control(void);
#endif
