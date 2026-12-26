/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stream_buffer.h"
#include "usart.h"
#include "tim.h"
#include "motor.h"
#include "adc.h"

#include <stdio.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
osSemaphoreId_t sem_handle_uart1;

StreamBufferHandle_t sb;
#define STREAM_BUFFER_LEN   256
#define DATA_BUFSIZE    100


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */


/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

osThreadId_t serial_task_handle;
const osThreadAttr_t serial_task_attributes = {
  .name = "serial",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t uartcmd_parse_task_handle;
const osThreadAttr_t uartcmd_parse_task_attributes = {
  .name = "uart_cmd_parse",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t adc_task_handle;
const osThreadAttr_t adc_task_attributes = {
  .name = "adc",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t motor_task_handle;
const osThreadAttr_t motor_task_attributes = {
    .name = "motor",
    .stack_size = 128 * 4,
    .priority = (osPriority_t) osPriorityNormal,
};


/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for myTimer01 */
osTimerId_t myTimer01Handle;
const osTimerAttr_t myTimer01_attributes = {
  .name = "myTimer01"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void cmdparse_task(void *argument);
void adc_task(void *argument);
void serial_task(void *argument);
void motor_task(void *argument);

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void Callback01(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void configureTimerForRunTimeStats(void);
unsigned long getRunTimeCounterValue(void);

/* USER CODE BEGIN 1 */
/* Functions needed when configGENERATE_RUN_TIME_STATS is on */
__weak void configureTimerForRunTimeStats(void)
{

}

__weak unsigned long getRunTimeCounterValue(void)
{
return 0;
}
/* USER CODE END 1 */

/* USER CODE BEGIN PREPOSTSLEEP */
__weak void PreSleepProcessing(uint32_t *ulExpectedIdleTime)
{
/* place for user code */
}

__weak void PostSleepProcessing(uint32_t *ulExpectedIdleTime)
{
/* place for user code */
}
/* USER CODE END PREPOSTSLEEP */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  sem_handle_uart1 = osSemaphoreNew(1, 0, NULL);

  sb = xStreamBufferCreate(STREAM_BUFFER_LEN, 1);
  if(sb != NULL)
  {
       
  }
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of myTimer01 */
  myTimer01Handle = osTimerNew(Callback01, osTimerPeriodic, NULL, &myTimer01_attributes);

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */  
  uartcmd_parse_task_handle = osThreadNew(cmdparse_task, NULL, &uartcmd_parse_task_attributes);

  adc_task_handle = osThreadNew(adc_task, NULL, &adc_task_attributes);

  serial_task_handle = osThreadNew(serial_task, NULL, &serial_task_attributes);
  
  motor_task_handle = osThreadNew(motor_task, NULL, &motor_task_attributes);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
    
    uint32_t next_wake_time = osKernelGetTickCount();
    const uint32_t period_ticks = pdMS_TO_TICKS(5000);
    uint8_t flag = 0;
    
    osTimerStart(myTimer01Handle, pdMS_TO_TICKS(5000)); //start softimer
    HAL_TIM_Base_Start(&htim3);

    /* Infinite loop */
    for(;;)
    {
        
        
        next_wake_time += period_ticks;
    	osDelayUntil(next_wake_time);
    }
  /* USER CODE END StartDefaultTask */
}

/* Callback01 function */
void Callback01(void *argument)
{
  /* USER CODE BEGIN Callback01 */
  printf("softimer update\n");
  /* USER CODE END Callback01 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
#define FLAG_START_ADC   0x01
#define FLAG_STOP_ADC    0x02
#define ADC_WORKDONE     0x04


#define FLAG_START_MOTOR   0x01
#define FLAG_STOP_MOTOR    0x02

void parse_uartcmd(void *buf)
{
    uint8_t *cmd = (uint8_t *)buf;
    
    if(!strncmp((const char *)cmd, "startadc", strlen("startadc")))
    {
        printf("44444444444444444\n");
        
        osThreadFlagsSet(adc_task_handle, (uint32_t)FLAG_START_ADC);
    }
    else if(!strncmp((const char *)cmd, "endadc", strlen("endadc")))
    {
        
        osThreadFlagsSet(adc_task_handle, (uint32_t)FLAG_STOP_ADC);
    }
    else if(!strncmp((const char *)cmd, "startmotor", strlen("startmotor")))
    {
        osThreadFlagsSet(motor_task_handle, (uint32_t)FLAG_START_MOTOR);
    }
    else if(!strncmp((const char *)cmd, "endmotor", strlen("endmotor")))
    {
        osThreadFlagsSet(motor_task_handle, (uint32_t)FLAG_STOP_MOTOR);
    }
}

void cmdparse_task(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
    uint8_t data_buf[DATA_BUFSIZE] = {0};
    uint8_t data_len = 0;
    
    /* Infinite loop */
    for(;;)
    {
    	data_len = xStreamBufferReceive(sb, data_buf, DATA_BUFSIZE, portMAX_DELAY);
        printf("2222222222222222\n");
        if(data_buf[data_len-1] == '\0')    
        {
            printf("33333333333333\n");
            parse_uartcmd(data_buf);
        }
    }
  /* USER CODE END StartDefaultTask */
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if(hadc->Instance == ADC1)
    {
        HAL_ADC_Stop_DMA(&hadc1);

        /* 通知任务传输已完成。 */
        osThreadFlagsSet(adc_task_handle, (uint32_t)ADC_WORKDONE);
    }
}

void adc_task(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
    uint32_t flags;
    uint16_t sensor_temp;
    
    /* Infinite loop */
    for(;;)
    {        
        flags = osThreadFlagsWait(FLAG_START_ADC|FLAG_STOP_ADC|ADC_WORKDONE, osFlagsWaitAny, 1000);
        //printf("555555555555555\n");
        if(flags == osFlagsErrorTimeout)
        {
            printf("adc flag wait timeout\n");            
        }
        else
        {
            if (flags & FLAG_START_ADC) 
            {
                printf("收到ADC启动命令\n");
                HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_convert_data, 10);
            }
            else if (flags & FLAG_STOP_ADC)
            {
                printf("收到ADC暂停命令\n");
                HAL_ADC_Stop_DMA(&hadc1);
            }
            else if (flags & ADC_WORKDONE)
            {
                sensor_temp = read_sensor_temperature();
                printf("sensor temp: %hu\n", sensor_temp);
            }
        }
    }
    
  /* USER CODE END StartDefaultTask */
}

void serial_task(void *argument)
{
    uint8_t data_buf[RX_BUF_SIZE];
    TickType_t stream_buf_wait_ticks = pdMS_TO_TICKS(100);
    uint8_t data_len;
    
    memset(rx_dma_buf, 0x00, rx_len);
  
    /* Infinite loop */
    for(;;)
    {
        osSemaphoreAcquire(sem_handle_uart1, osWaitForever);

        //串口回显
        rx_len--;
        rx_dma_buf[rx_len++] = '\r';
        rx_dma_buf[rx_len++] = '\n';
        UART1_DMA_Send(rx_dma_buf, rx_len);

        //处理数据
        rx_dma_buf[rx_len-2] = '\0';
        memcpy(data_buf, rx_dma_buf, --rx_len);
    	data_len = xStreamBufferSend(sb, data_buf, rx_len, stream_buf_wait_ticks);
        printf("11111111111\n");

        //清理工作
        memset(rx_dma_buf, 0x0, rx_len);
        rx_len = 0;
        
        //重新启动DMA接收下一帧
        HAL_UART_Receive_DMA(&huart1, rx_dma_buf, RX_BUF_SIZE);
    }
  /* USER CODE END StartDefaultTask */
}

void motor_task(void *argument)
{
    uint32_t flags;

    struct stepmotor fb_motor;
    struct stepmotor adf_motor;
    memset((void *)&fb_motor, 0x00, sizeof(struct stepmotor));
    memset((void *)&adf_motor, 0x00, sizeof(struct stepmotor));
    
    for ( ;; )
    {
        flags = osThreadFlagsWait(FLAG_START_MOTOR|FLAG_STOP_MOTOR, osFlagsWaitAny, osWaitForever);
        printf("66666666666\n");
        if (flags & FLAG_START_MOTOR) 
        {
            printf("收到MOTOR启动命令\n");
            motor_config(&fb_motor);
            motor_set_state(FB_MOTOR, MOTOR_ACCEL);

            /* 使能更新中断 */
            __HAL_TIM_ENABLE_IT(&htim3, TIM_IT_UPDATE);
            __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
            __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_CC1);

            /* 启动 PWM 输出（开 DMA） */
            HAL_TIM_PWM_Start_DMA(&htim3, TIM_CHANNEL_1, (const uint32_t *)accel_table, MOTOR_ACCEL_TABLE_SIZE);     
        }
        if (flags & FLAG_STOP_ADC)
        {
            printf("收到MOTOR暂停命令\n");               
            motor_set_state(FB_MOTOR, MOTOR_DECEL);
        }
    }
}

/* USER CODE END Application */

