#include "main.h"
#include "BLUESERIAL.h"
#include "usart.h"
char RxPacket[100];
uint8_t RxFlag,RxBuffer;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    static uint8_t RxState,Count;
    static int8_t RxData;
    if (huart->Instance == USART2)
    {
        RxData=RxBuffer;
        if (RxState==0&&RxFlag==0)
        {
           if (RxData=='[')
           {
                RxState=1;
                Count=0;
           }
           
        }
        else if (RxState==1)
        {
            if (RxData==']')
            {
                RxState=0;
                RxFlag=1;
                RxPacket[Count]='\0';
            }
            else if(Count<99)
            {
                RxPacket[Count]=RxData;
                Count++;
            }
            
        }
        HAL_UART_Receive_IT(&huart2, &RxBuffer, 1);
    }
}
