#include "main.h"
#include "PID.h"
void PID_Init(PID_T *p)
{
    p->Target=0;
    p->Actual=0;
    p->Error0=0;
    p->Error1=0;
    p->Errorint=0;
    p->Out=0;
}

void PID_Update(PID_T *p)
{
    p->Error1 = p->Error0;
    p->Error0=p->Target-p->Actual;
    if (p->Ki!=0)
    {
        p->Errorint+=p->Error0;
        if (p->Errorint>p->ErrorintMax)
        {
            p->Errorint=p->ErrorintMax;
        }
        else if (p->Errorint<p->ErrorintMin)
        {
            p->Errorint=p->ErrorintMin;
        }
    }
    else
    {
        p->Errorint=0;
    }
    p->Out=p->Kp*p->Error0+p->Ki*p->Errorint+p->Kd*(p->Error0-p->Error1);
    if (p->Out>0)
    {
        p->Out+=p->OutOffset;
    }
    else if (p->Out<0)
    {
        p->Out-=p->OutOffset;
    }
    
    if (p->Out>p->OutMax)
    {
        p->Out=p->OutMax;
    }
    else if (p->Out<p->OutMin)
    {
        p->Out=p->OutMin;
    }
}
