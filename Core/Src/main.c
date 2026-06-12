/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "BLUESERIAL.h"
#include "string.h"
#include "stdlib.h"
#include "MPU6050.h"
#include "KEY.h"
#include "math.h"
#include "PID.h"
#include "MOTOR.h"
#include "ENCODER.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t RunFlag;
int16_t Accx,Accy,Accz,Gyrox,Gyroy,Gyroz;
float AngleAcc,AngleGyro,Angle;
PID_T AnglePID={
  .Kp=2.5,
  .Ki=0.05,
  .Kd=2,
  .OutMax=100,
  .OutMin=-100,
  .ErrorintMax=400,
  .ErrorintMin=-400,
};
PID_T SpeedPID={
  .Kp=2,
  .Ki=0.1,
  .Kd=0,
  .OutMax=30,
  .OutMin=-30,
  .ErrorintMax=500,
  .ErrorintMin=-500,
};
PID_T TurnPID={
  .Kp=4,
  .Ki=3,
  .Kd=0,
  .OutMax=100,
  .OutMin=-100,
  .ErrorintMax=30,
  .ErrorintMin=-30,
};
int8_t AvePwm,DifPwm,LeftPwm,RightPwm;
float AveSpeed,DifSpeed,LeftSpeed,RightSpeed;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_I2C2_Init();
  MX_TIM2_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  uint8_t KeyNum;
  HAL_UART_Receive_IT(&huart2, &RxBuffer, 1);
  MPU6050_Init();
  HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_ALL);
  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
  HAL_TIM_Base_Start_IT(&htim1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /**亮灯和按键 */
    if (RunFlag)
    {
      HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
    }
    else
    {
      HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
    }
    KeyNum=Key_GetNum();
    if (KeyNum)
    {
      if (RunFlag==0)
      {
        PID_Init(&AnglePID);
        PID_Init(&SpeedPID);
        PID_Init(&TurnPID);
        RunFlag=1;
      }
      else
      {
        RunFlag=0;
      }
      
    }


    /**蓝牙 */
    if (RxFlag==1)
    {
      char*Tag=strtok(RxPacket,",");
      if (strcmp(Tag,"joystick")==0)
      {
       int8_t LH=atoi(strtok(NULL,","));
       int8_t LV=atoi(strtok(NULL,","));
       int8_t RH=atoi(strtok(NULL,","));
       int8_t RV=atoi(strtok(NULL,","));
       SpeedPID.Target=LV/25.0;
       TurnPID.Target=RH/25.0;
      }
      RxFlag=0;
    }
    // printf("[plot,%f,%f]",SpeedPID.Target,TurnPID.Target);
    printf("[plot,%f,%f,%f]",AnglePID.Errorint,SpeedPID.Errorint,TurnPID.Errorint);  
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  static uint8_t Count1,Count2;
  if (htim==&htim1)
  {
    Key_Tick();
    Count1++; Count2++;
    if (Count1==10)
    {
      Count1=0;
      MPU6050_GetData(&Accx, &Accy, &Accz, &Gyrox, &Gyroy, &Gyroz);
      AngleAcc=-atan2(Accx,Accz)/3.14*180;
      AngleAcc-=1.5;
      AngleGyro=Angle+Gyroy/32768.0*0.01*2000;
      float lvbo=0.01;
      Angle=lvbo*AngleAcc+(1-lvbo)*AngleGyro;
      if (Angle>30||Angle<-30)
      {
        RunFlag=0;
      }
      if (RunFlag)
      {
        AnglePID.Actual=Angle;
        PID_Update(&AnglePID);
        AvePwm=-AnglePID.Out;
        LeftPwm=AvePwm+DifPwm/2;
        RightPwm=AvePwm-DifPwm/2;
        if (LeftPwm>100)
        {
          LeftPwm=100;
        }
        if (LeftPwm<-100)
        {
          LeftPwm=-100;
        }
        if (RightPwm>100)
        {
          RightPwm=100;
        }
        if (RightPwm<-100)
        {
          RightPwm=-100;
        }
        MOTOR_SetPwm(1,LeftPwm);
        MOTOR_SetPwm(2,RightPwm);
      }
      else
      {
        MOTOR_SetPwm(1,0);
        MOTOR_SetPwm(2,0);
      }
      
    }
    if (Count2==50)
    {
      Count2=0;
      LeftSpeed=ENCODER_Get(1)/44.0/0.05/9.27;
      RightSpeed=ENCODER_Get(2)/44.0/0.05/9.27;
      AveSpeed=(LeftSpeed+RightSpeed)/2;
      DifSpeed=LeftSpeed-RightSpeed;
      if (RunFlag)
      {
        /**速度环 */
        SpeedPID.Actual=AveSpeed;
        PID_Update(&SpeedPID);
        AnglePID.Target=SpeedPID.Out;
        /**转向 */
        TurnPID.Actual=DifSpeed;
        PID_Update(&TurnPID);  
        DifPwm=TurnPID.Out;
      }
      
    }
    
  }
  
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
