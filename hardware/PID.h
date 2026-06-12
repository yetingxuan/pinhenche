#ifndef __PID_H__
#define __PID_H__ 
typedef struct {
    float Kp;
    float Ki;
    float Kd;
    float Error0;
    float Error1;
    float Errorint;
    float ErrorintMax;
    float ErrorintMin;
    float Target;
    float Actual;
    float Out;
    float OutMax;
    float OutMin;
    float OutOffset;
}PID_T;


void PID_Init(PID_T *p);
void PID_Update(PID_T *p);
#endif

