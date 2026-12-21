/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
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

/* USER CODE BEGIN 0 */
#include <stdio.h>
#include "main.h"

#include "motor.h"

enum {
        TIMER2 = 2,
        TIMER3,
        TIMER4
};

enum timer_channel{
        CHANNEL1 = 1,
        CHANNEL2,
        CHANNEL3,
        CHANNEL4
};

static uint16_t s_timer3_duty1 = 0;
static uint16_t s_timer3_duty2 = 0;

void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle);

/* USER CODE END 0 */

TIM_HandleTypeDef htim3;
DMA_HandleTypeDef hdma_tim3_ch1_trig;

/* TIM3 init function */
void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 6399;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 9999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 5000;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_TIM_ENABLE_OCxPRELOAD(&htim3, TIM_CHANNEL_1);
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspInit 0 */

  /* USER CODE END TIM3_MspInit 0 */
    /* TIM3 clock enable */
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* TIM3 DMA Init */
    /* TIM3_CH1_TRIG Init */
    hdma_tim3_ch1_trig.Instance = DMA1_Channel6;
    hdma_tim3_ch1_trig.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_tim3_ch1_trig.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_tim3_ch1_trig.Init.MemInc = DMA_MINC_ENABLE;
    hdma_tim3_ch1_trig.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma_tim3_ch1_trig.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_tim3_ch1_trig.Init.Mode = DMA_NORMAL;
    hdma_tim3_ch1_trig.Init.Priority = DMA_PRIORITY_HIGH;
    if (HAL_DMA_Init(&hdma_tim3_ch1_trig) != HAL_OK)
    {
      Error_Handler();
    }

    /* Several peripheral DMA handle pointers point to the same DMA handle.
     Be aware that there is only one channel to perform all the requested DMAs. */
    __HAL_LINKDMA(tim_baseHandle,hdma[TIM_DMA_ID_CC1],hdma_tim3_ch1_trig);
    __HAL_LINKDMA(tim_baseHandle,hdma[TIM_DMA_ID_TRIGGER],hdma_tim3_ch1_trig);

    /* TIM3 interrupt Init */
    HAL_NVIC_SetPriority(TIM3_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspInit 1 */

  /* USER CODE END TIM3_MspInit 1 */
  }
}
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(timHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspPostInit 0 */

  /* USER CODE END TIM3_MspPostInit 0 */

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**TIM3 GPIO Configuration
    PA6     ------> TIM3_CH1
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN TIM3_MspPostInit 1 */

  /* USER CODE END TIM3_MspPostInit 1 */
  }

}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspDeInit 0 */

  /* USER CODE END TIM3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM3_CLK_DISABLE();

    /* TIM3 DMA DeInit */
    HAL_DMA_DeInit(tim_baseHandle->hdma[TIM_DMA_ID_CC1]);
    HAL_DMA_DeInit(tim_baseHandle->hdma[TIM_DMA_ID_TRIGGER]);

    /* TIM3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspDeInit 1 */

  /* USER CODE END TIM3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/**
  * @brief This function handles TIM3 global interrupt.
  */
void TIM3_IRQHandler(void)
{
    /* USER CODE BEGIN TIM3_IRQn 0 */

    /* USER CODE END TIM3_IRQn 0 */
    HAL_TIM_IRQHandler(&htim3);
    /* USER CODE BEGIN TIM3_IRQn 1 */

    /* USER CODE END TIM3_IRQn 1 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM2 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    uint32_t cursteps;
    uint16_t curdelsteps;
    
    /* USER CODE BEGIN Callback 0 */

    /* USER CODE END Callback 0 */
    if (htim->Instance == TIM2)
    {
        HAL_IncTick();
    }
    
    /* USER CODE BEGIN Callback 1 */
    if (htim->Instance == TIM3)
    {
        if(motor_get_state(FB_MOTOR) != MOTOR_STOP)
        {
            motor_step_inc(FB_MOTOR);
            cursteps = motor_get_currentsteps(FB_MOTOR);
            if((motor_get_state(FB_MOTOR) == MOTOR_ACCEL)
                && (motor_get_currentsteps(FB_MOTOR) < motor_get_accelsteps(FB_MOTOR)))
            {
                __HAL_TIM_SET_AUTORELOAD(&htim3, (accel_table[cursteps]<<1)-1);
            }
            else if((motor_get_state(FB_MOTOR) == MOTOR_CONST)
                && (motor_get_currentsteps(FB_MOTOR) == motor_conststage_last_step()))
            {
                cursteps = motor_get_accelsteps(FB_MOTOR);
                //__HAL_DMA_ENABLE(&hdma_tim3_ch1_trig);                
                //__HAL_TIM_ENABLE_DMA(&htim3, TIM_DMA_CC1);
                __HAL_TIM_SET_AUTORELOAD(&htim3, (accel_table[cursteps]<<1)-1);
            }
            else if((motor_get_state(FB_MOTOR) == MOTOR_DECEL)
                && (motor_get_currentdelsteps(FB_MOTOR) < motor_get_decelsteps(FB_MOTOR)))
            {
                motor_delstep_inc(FB_MOTOR);
                curdelsteps = motor_get_currentdelsteps(FB_MOTOR) + motor_get_accelsteps(FB_MOTOR);
                __HAL_TIM_SET_AUTORELOAD(&htim3, (accel_table[curdelsteps]<<1)-1);
            }

            /* motor状态机切换 */
            if(motor_get_currentsteps(FB_MOTOR) == (motor_get_accelsteps(FB_MOTOR)-1))
            {
                __HAL_TIM_DISABLE_DMA(&htim3, TIM_DMA_CC1);
                //__HAL_DMA_DISABLE(&hdma_tim3_ch1_trig);
            }
            else if(motor_get_currentsteps(FB_MOTOR) == motor_get_accelsteps(FB_MOTOR))
            {
                motor_set_state(FB_MOTOR, MOTOR_CONST);
            }
            else if(motor_get_currentsteps(FB_MOTOR) == (motor_conststage_last_step()-1))
            {
                __HAL_TIM_ENABLE_DMA(&htim3, TIM_DMA_CC1);
            }
            else if(motor_get_currentsteps(FB_MOTOR) == motor_conststage_last_step())
            {
                motor_set_state(FB_MOTOR, MOTOR_DECEL);
            }
            else if(motor_get_currentsteps(FB_MOTOR) == motor_get_totalsteps(FB_MOTOR))
            {
                motor_set_state(FB_MOTOR, MOTOR_STOP);
                motor_set_currentdelsteps(FB_MOTOR, 0);
                motor_set_currentsteps(FB_MOTOR, 0);
                HAL_TIM_PWM_Stop_DMA(&htim3, TIM_CHANNEL_1);
            }
        }
        
    }
    /* USER CODE END Callback 1 */
}

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        // 通道1 匹配
        
    }
    else if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
    {
        // 通道2 匹配
    }
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM3) return;
    
    // 必须判断具体通道
    if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        // 仅在 CH1 脉冲结束时执行，避免多通道重复进入
        //printf("CCR1 irq\n");
    }
}

void timer3_set_pwm_pulsewidth(uint8_t channel, uint16_t value)
{
    if(channel < CHANNEL1 || channel > CHANNEL4)
    {
        printf("invalid timer channel\n");
        return;
    }
    
    switch (channel)
    {
        case CHANNEL1:
            s_timer3_duty1 = value;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, s_timer3_duty1);    //pwm占空比设置为50%    
            break;
        case CHANNEL2:
            s_timer3_duty2 = value;            
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, s_timer3_duty2);    //pwm占空比设置为50%    
            break;
        default:
            printf("unknown\n");
    }
}

/* USER CODE END 1 */

