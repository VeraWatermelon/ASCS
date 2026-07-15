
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


void PID_Inc_Init(PID_Inc_t *p)
{
    p->kp = 0.0f;
    p->ki = 0.0f;
    p->kd = 0.0f;
    
    p->Error0 = 0.0f;
    p->Error1 = 0.0f;
    p->Error2 = 0.0f;
    
    p->OutMax = 100.0f;   
    p->OutMin = -100.0f;
    p->DeltaOut = 0.0f;
}


float PID_Inc_Update(PID_Inc_t *p, float target, float actual)
{

    p->Error2 = p->Error1;
    p->Error1 = p->Error0;
    p->Error0 = target - actual;
    
    // u(k) = Kp*[e(k)-e(k-1)] + Ki*e(k) + Kd*[e(k)-2*e(k-1)+e(k-2)]
    float delta = p->kp * (p->Error0 - p->Error1)
                + p->ki * p->Error0
                + p->kd * (p->Error0 - 2.0f*p->Error1 + p->Error2);
    
    if (delta > p->OutMax) delta = p->OutMax;
    if (delta < p->OutMin) delta = p->OutMin;
    
    p->DeltaOut = delta;
    
    return delta;  
}

float PID_Inc_Update_WithDeadzone(PID_Inc_t *p, float target, float actual, float deadzone)
{
    float error = target - actual;
    

    if (error > -deadzone && error < deadzone) {	//误差过小不考虑	
        error = 0.0f;
    }
    

    p->Error2 = p->Error1;
    p->Error1 = p->Error0;
    p->Error0 = error;
    

    float delta = p->kp * (p->Error0 - p->Error1)
                + p->ki * p->Error0
                + p->kd * (p->Error0 - 2.0f*p->Error1 + p->Error2);
    
    if (delta > p->OutMax) delta = p->OutMax;
    if (delta < p->OutMin) delta = p->OutMin;
    
    p->DeltaOut = delta;
    return delta;
}