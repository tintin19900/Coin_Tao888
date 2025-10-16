/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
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
char msg[50];
uint8_t rxByte = 0;           // buffer รับค่า uint8_t จาก UART5
volatile uint8_t rxReady5 = 0; // flag แจ้งว่ารับค่าเสร็จ
volatile uint8_t servoBusy = 0;
int coin_count = 0;
uint8_t last_state = 0;
uint8_t current_state = 0;
uint32_t last_debounce_time = 0;
uint32_t lastInterruptTime = 0;
uint32_t debounce_delay = 300; // ms
uint8_t coinSignal = 0;
int i = 0;
uint8_t start_angle = 90;
uint8_t end_angle = 130;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Set_Servo_Angle (TIM_HandleTypeDef *htim, uint32_t channel , uint8_t  angle){
	//angle 0 = 108 , angle 90 = 325  ,angle 180 = 542
	// 108 for 0.5ms (0 degree) and 325 for 1.5ms (90 degree) and 542 for 2.5ms (180 degree)
	uint32_t pulse_lenght = 108 + (angle * (542 - 108)/180);
	__HAL_TIM_SET_COMPARE(htim, channel, pulse_lenght);
}


void Servo_DoOneLoop(void) {
    for (uint8_t angle = 90; angle > 30 ; angle -= 10) {
        Set_Servo_Angle(&htim2, TIM_CHANNEL_1, angle);
        HAL_Delay(50);
    }
    for (uint8_t angle = 30; angle < 90 ; angle += 10) {
        Set_Servo_Angle(&htim2, TIM_CHANNEL_1, angle);
        HAL_Delay(50);
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)   // ตรวจสอบ UART5
    {
        rxReady5 = 1;               // แจ้งว่ามีข้อมูลใหม่
        HAL_UART_Receive_IT(&huart2, &rxByte, 1); // รับต่อเนื่อง
        sprintf(msg, "Receive form usart2 %d\r\n", rxByte);
        HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

    }
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_2)
    {
        uint32_t currentTime = HAL_GetTick();

        // ถ้าเวลาห่างจากครั้งล่าสุดน้อยกว่า 200ms ให้ข้าม (ignore noise)
        if ((currentTime - lastInterruptTime) < 200) return;

        // รอให้สัญญาณกลับลง LOW เพื่อกันการ trigger ซ้ำ
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2) == GPIO_PIN_RESET)
        {
            coin_count++;
            sprintf(msg, "Coin Inserted %d\r\n", coin_count);
            HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

            // ส่ง flag coin ผ่าน UART5 ไปอีกบอร์ด
            uint8_t coinFlag = 0x69;
            HAL_UART_Transmit(&huart2, &coinFlag, sizeof(coinFlag), 200);
            sprintf(msg, "Coin Flag %d\r\n", coinFlag);
            HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

            lastInterruptTime = currentTime;

        }
    }
}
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
  MX_TIM2_Init();
  MX_USART3_UART_Init();
  MX_UART5_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_UART_Transmit(&huart3, (uint8_t*)"UART OK\r\n", 9, HAL_MAX_DELAY);
  HAL_UART_Receive_IT(&huart2, &rxByte, 1);
  Set_Servo_Angle(&htim2, TIM_CHANNEL_1, start_angle);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//	    sprintf(msg, "Norm state");
//		HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
//		HAL_Delay(1000);
	  //0-90

//	  for (uint8_t angle = 0; angle <= 130; angle+=10){
//	  Set_Servo_Angle(&htim2,TIM_CHANNEL_1 ,angle );
//	  HAL_Delay(100);
//	  }
//	  //90-0
//
//	  	  uint8_t angle = 0;
//		  Set_Servo_Angle(&htim2,TIM_CHANNEL_1 ,angle );
//	 	  HAL_Delay(100);
	  /* --- ส่วนที่ 1 : ตรวจจับเหรียญ --- */
//	     current_state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2);
//
//	     if (current_state != last_state) {
//
//	         last_debounce_time = HAL_GetTick();
//	         sprintf(msg, "last %d\r\n", i);
//	         HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
//	         i++;
//	     }
//
//	     if ((HAL_GetTick() - last_debounce_time) > debounce_delay) {
//	             coin_count++;
//	             sprintf(msg, "Coin Inserted %d\r\n", coin_count);
//	             HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
//	     }
//
//	     last_state = current_state;
//	  if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2) == 1){
//	  	  uint32_t currentTime = HAL_GetTick();
//
//	     // Debounce: ignore triggers within 50ms
//	     if ((currentTime - lastInterruptTime) > 300 && HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2) == 1 )
//	     {
//	       i++;
//	       sprintf(msg, "Coin Inserted %d\r\n",i);
//	       HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
//
//	       lastInterruptTime = currentTime;
//	     }
//	   }
//  }

	  if (rxReady5 && !servoBusy)
	         {
	             rxReady5 = 0;
	             uint8_t loopCount = rxByte; // จำนวนรอบจาก UART5

	             sprintf(msg, "Received loops: %d\r\n", loopCount);
	             HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

	             servoBusy = 1;
	             for (int n = 0; n < loopCount; n++)
	             {
	            	 Servo_DoOneLoop();
	                 sprintf(msg, "Loop %d\r\n", n + 1);
	                 HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

	                 // หมุน servo
	             }
	             servoBusy = 0;

//	             sprintf(msg, "Done %d loops.\r\n", loopCount);
//	             HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
	         }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 216;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_7) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
