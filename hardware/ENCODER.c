#include "main.h"
#include "tim.h"
int16_t ENCODER_Get(uint8_t n)
{
    int16_t Temp=0;
    if (n==1)
    {
        Temp =__HAL_TIM_GetCounter(&htim3);
        __HAL_TIM_SetCounter(&htim3,0);
    }
    else if (n==2)
    {
        Temp =__HAL_TIM_GetCounter(&htim4);
        __HAL_TIM_SetCounter(&htim4,0);
    }
    return Temp;
}
