#include "main.h"
uint8_t KeyNum;
uint8_t Key_GetNum(void)
{ 
    uint8_t temp;
    temp=KeyNum;
    KeyNum=0;
    return temp;
}

uint8_t KeyGetState(void)
{ 
    if (HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)==GPIO_PIN_RESET)
    {
        return 1;
    }
    else if (HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)==GPIO_PIN_RESET)
    {
        return 2;
    }
    else if (HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_RESET)
    {
        return 3;
    }
    else if (HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_4)==GPIO_PIN_RESET)
    {
        return 4;
    }
        return 0;
}
void Key_Tick(void)
{ 
    static uint8_t Count;
    static uint8_t Current,Previous;
    Count++;
    if (Count==20)
    {
        Count=0;
        Previous = Current;
        Current=KeyGetState();
        if (Previous!=0&&Current==0)
        {
            KeyNum=Previous;
        }
    }

}

