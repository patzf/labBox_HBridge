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
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
void shell_out (char *buff, int length)
{
  HAL_UART_Transmit_DMA(&huart2, (uint8_t *) buff, length);
  shell_state.busy = 1;  // DMA transfer in progress.
}

void shell_get_byte (char *c)
{
  HAL_UART_Receive_IT(&huart2, (uint8_t *) c, 1);
}

void HAL_UART_TxCpltCallback (UART_HandleTypeDef *huart)
{
  // Verify which USART we're dealing with:
  if (huart->Instance == USART2)  // UART used by the shell
    shell_state.busy = 0;  // Transfer complete : clear the flag
}

void HAL_UART_RxCpltCallback (UART_HandleTypeDef *huart)
{
  // Verify which USART we're dealing with :
  if (huart->Instance == USART2)  // UART used by the shell
    shell_in (shell_state.c);  // Feed the byte to the shell
}


// TIM1_CH1  -> Q2
// TIM1_CH1N -> Q1
// TIM2_CH2N -> Q3
// TIM2_CH2  -> Q4

void Start_PWM(void)
{

  //Enable the two driver ICs
  HAL_GPIO_WritePin(EN_Q1_DRV_IN_GPIO_Port, EN_Q1_DRV_IN_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(EN_Q2_DRV_IN_GPIO_Port, EN_Q2_DRV_IN_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(EN_Q3_DRV_IN_GPIO_Port, EN_Q3_DRV_IN_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(EN_Q4_DRV_IN_GPIO_Port, EN_Q4_DRV_IN_Pin, GPIO_PIN_SET);


  //RM 29.6.20: Set MOE bit
  //Have to be set additionally to the output compare enable bits CCxE und CCxNE in TIM1_CCER to get PWM output
  TIM1->BDTR |= 0x8000;

  // RM 29.3.4: Counter modes: Center-aligned mode (up/down counting)
  // In center-aligned mode, the counter counts from 0 to the autoreload value (content of the TIMx_ARR register) – 1, generates a counter overflow event,
  // then counts from the autoreload value down to 1 and generates a counter underflow event. Then it restarts counting from 0.

  // RM 29.6.13: TIM1 perscaler : 16Bit register TIM1_PSC

  // Set TIM1 period via ARR register
  TIM1->ARR = (uint32_t) FTIM_PSC_CK/(PSC+1)*TPWM_TIM1;

  // RM 29.3.17: Complementary outputs and dead-time insertion
  // ttim_ker_ck = APB2 clock
  // see https://community.st.com/t5/stm32-mcus-products/stm32g431-tim-ker-ck-tim-pclk-source/td-p/643283
  // bei 170MHz -> tDTS = 4 cycles = 23.5 ns
  // mit DTG[7:0] = 0b110 10110  --> dt = (32 + 2 )*8*tdts ~ 1.6µs deadtime
  TIM1->BDTR &= 0xFFFFFF00; // set DTG[7:0] to 0
  TIM1->BDTR |= 0b10010101; // DTG[7:0] = 0b10 010101  --> dt = (64 + 21 )*2*tdts ~ 1µs deadtime

  //RM 29.6.1
  // Some setting done by GUI, e.g. CMS setting for center aligned mode 3

  // division ratio between the timer clock (tim_ker_ck) frequency and sampling clock used by the digital filters (tim_etr_in, tim_tix)
  TIM1->CR1 |= 0x00000100; //todo fix // CKD[1:0]:10 tDTS = 4 × ttim_ker_ck.
  // DTG[7:5] = 0xx  -> DT = DTG[7:0]x tdtg with tdtg = tDTS
  // DTG[7:5] = 010 -> DT


  // Channel 1
  TIM1->CCR1 = 600; //RM 29.6.16


  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  //HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);


  TIM1->CCR2 = 600; //CCR für CHANNEL2
  //TIM1->CCER |= 32; // CC2P = 1 -> active low
  TIM1->CCER |= 128; // CC2NP = 1 -> active low
  //HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);

  //CCER: Capture/compare enable register
}


void Stop_PWM(void)
{
	 HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
	 HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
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
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  //Start_PWM();

  while (1)
  {

	shell_fp();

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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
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
