#ifndef __PID_H
#define __PID_H

typedef struct {

    float kp;
    float ki;
    float kd;
    

    float Error0;   
    float Error1;   
    float Error2;  
    

    float OutMax;
    float OutMin;
    

    float DeltaOut;
} PID_Inc_t;

void PID_Inc_Init(PID_Inc_t *p);
float PID_Inc_Update(PID_Inc_t *p, float target, float actual);
float PID_Inc_Update_WithDeadzone(PID_Inc_t *p, float target, float actual, float deadzone);

#endif