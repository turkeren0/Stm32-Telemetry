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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "telemetry.h"

#include "hafiza.h"

#include <stdint.h>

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

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM7_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  Telemetry_Init(&huart2);

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_TIM7_Init();
  /* USER CODE BEGIN 2 */

  EP_Init();


  HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
  LL_TIM_EnableCounter(TIM7);
  LL_TIM_EnableIT_UPDATE(TIM7);

  // PID ile alakalı kısım
  /* ESKİ
  EP_PIDGain_Read(0, &roll_in_kp, &roll_in_ki, &roll_in_kd, &roll_in_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 0, roll_in_kp, roll_in_ki, roll_in_kd, roll_in_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(1, &roll_out_kp, &roll_out_ki, &roll_out_kd, &roll_out_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 1, roll_out_kp, roll_out_ki, roll_out_kd, roll_out_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(2, &pitch_in_kp, &pitch_in_ki, &pitch_in_kd, &pitch_in_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 2, pitch_in_kp, pitch_in_ki, pitch_in_kd, pitch_in_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(3, &pitch_out_kp, &pitch_out_ki, &pitch_out_kd, &pitch_out_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 3, pitch_out_kp, pitch_out_ki, pitch_out_kd, pitch_out_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(4, &yaw_heading_kp, &yaw_heading_ki, &yaw_heading_kd, &yaw_heading_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 4, yaw_heading_kp, yaw_heading_ki, yaw_heading_kd, yaw_heading_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(5, &yaw_rate_kp, &yaw_rate_ki, &yaw_rate_kd, &yaw_rate_ke);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 5, yaw_rate_kp, yaw_rate_ki, yaw_rate_kd, yaw_rate_ke);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
  ESKİ SONA ERDİ */


  EP_PIDGain_Read(0, &p_1_1, &p_1_2, &p_1_3, &p_1_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 0, p_1_1, p_1_2, p_1_3, p_1_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(1, &p_2_1, &p_2_2, &p_2_3, &p_2_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 1, p_2_1, p_2_2, p_2_3, p_2_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(2, &p_3_1, &p_3_2, &p_3_3, &p_3_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 2, p_3_1, p_3_2, p_3_3, p_3_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(3, &p_4_1, &p_4_2, &p_4_3, &p_4_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 3, p_4_1, p_4_2, p_4_3, p_4_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(4, &p_5_1, &p_5_2, &p_5_3, &p_5_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 4, p_5_1, p_5_2, p_5_3, p_5_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  EP_PIDGain_Read(5, &p_6_1, &p_6_2, &p_6_3, &p_6_4);
  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 5, p_6_1, p_6_2, p_6_3, p_6_4);
  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);

  // PID ile alakalı kısım sona erdi


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */

	  if(telemetry_rx_cplt_flag == 1)
	  {
		  telemetry_rx_cplt_flag = 0;

		  unsigned char chksum = 0xff;
		  for(int i=0;i<19;i++) chksum = chksum - telemetry_rx_buf[i];

		  if(chksum == telemetry_rx_buf[19])
		  {
			  //if (is_armed == 1) // Arm edilmişse çık , ayrıca değişkeni extern yapmayı veya güncellemeyi unutma
			  //{
			  //	return;
			  //}
			  switch(telemetry_rx_buf[2])
			  {
			  case 0:
				  p_1_1 = *(float*)&telemetry_rx_buf[3];
				  p_1_2 = *(float*)&telemetry_rx_buf[7];
				  p_1_3 = *(float*)&telemetry_rx_buf[11];
				  p_1_4 = *(float*)&telemetry_rx_buf[15];
				  EP_PIDGain_Write(telemetry_rx_buf[2], p_1_1, p_1_2, p_1_3, p_1_4);
				  EP_PIDGain_Read(telemetry_rx_buf[2], &p_1_1, &p_1_2, &p_1_3, &p_1_4);
				  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_1_1, p_1_2, p_1_3, p_1_4);
				  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
				  break;
			  case 1:
			      p_2_1 = *(float*)&telemetry_rx_buf[3];
			      p_2_2 = *(float*)&telemetry_rx_buf[7];
			      p_2_3 = *(float*)&telemetry_rx_buf[11];
			      p_2_4 = *(float*)&telemetry_rx_buf[15];
			      EP_PIDGain_Write(telemetry_rx_buf[2], p_2_1, p_2_2, p_2_3, p_2_4);
			      EP_PIDGain_Read(telemetry_rx_buf[2], &p_2_1, &p_2_2, &p_2_3, &p_2_4);
			      Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_2_1, p_2_2, p_2_3, p_2_4);
			      HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
			      break;
			  case 2:
				  p_3_1 = *(float*)&telemetry_rx_buf[3];
				  p_3_2 = *(float*)&telemetry_rx_buf[7];
				  p_3_3 = *(float*)&telemetry_rx_buf[11];
				  p_3_4 = *(float*)&telemetry_rx_buf[15];
				  EP_PIDGain_Write(telemetry_rx_buf[2], p_3_1, p_3_2, p_3_3, p_3_4);
				  EP_PIDGain_Read(telemetry_rx_buf[2], &p_3_1, &p_3_2, &p_3_3, &p_3_4);
				  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_3_1, p_3_2, p_3_3, p_3_4);
				  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
				  break;
			  case 3:
				  p_4_1 = *(float*)&telemetry_rx_buf[3];
				  p_4_2 = *(float*)&telemetry_rx_buf[7];
				  p_4_3 = *(float*)&telemetry_rx_buf[11];
				  p_4_4 = *(float*)&telemetry_rx_buf[15];
				  EP_PIDGain_Write(telemetry_rx_buf[2], p_4_1, p_4_2, p_4_3, p_4_4);
				  EP_PIDGain_Read(telemetry_rx_buf[2], &p_4_1, &p_4_2, &p_4_3, &p_4_4);
				  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_4_1, p_4_2, p_4_3, p_4_4);
				  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
				  break;
			  case 4:
				  p_5_1 = *(float*)&telemetry_rx_buf[3];
				  p_5_2 = *(float*)&telemetry_rx_buf[7];
				  p_5_3 = *(float*)&telemetry_rx_buf[11];
				  p_5_4 = *(float*)&telemetry_rx_buf[15];
				  EP_PIDGain_Write(telemetry_rx_buf[2], p_5_1, p_5_2, p_5_3, p_5_4);
				  EP_PIDGain_Read(telemetry_rx_buf[2], &p_5_1, &p_5_2, &p_5_3, &p_5_4);
				  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_5_1, p_5_2, p_5_3, p_5_4);
				  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
				  break;
			  case 5:
				  p_6_1 = *(float*)&telemetry_rx_buf[3];
				  p_6_2 = *(float*)&telemetry_rx_buf[7];
				  p_6_3 = *(float*)&telemetry_rx_buf[11];
				  p_6_4 = *(float*)&telemetry_rx_buf[15];
				  EP_PIDGain_Write(telemetry_rx_buf[2], p_6_1, p_6_2, p_6_3, p_6_4);
				  EP_PIDGain_Read(telemetry_rx_buf[2], &p_6_1, &p_6_2, &p_6_3, &p_6_4);
				  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[2], p_6_1, p_6_2, p_6_3, p_6_4);
				  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
				  break;
			  /* --- Veri İsteme Talebi (Read Requests) --- */
			  case 0x10:
			              switch(telemetry_rx_buf[3])
			              {
			              case 0:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_1_1, p_1_2, p_1_3, p_1_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 1:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_2_1, p_2_2, p_2_3, p_2_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 2:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_3_1, p_3_2, p_3_3, p_3_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 3:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_4_1, p_4_2, p_4_3, p_4_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 4:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_5_1, p_5_2, p_5_3, p_5_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 5:
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], telemetry_rx_buf[3], p_6_1, p_6_2, p_6_3, p_6_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              case 6: // Tüm verileri gönder
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 0, p_1_1, p_1_2, p_1_3, p_1_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 1, p_2_1, p_2_2, p_2_3, p_2_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 2, p_3_1, p_3_2, p_3_3, p_3_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 3, p_4_1, p_4_2, p_4_3, p_4_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 4, p_5_1, p_5_2, p_5_3, p_5_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  Encode_Msg_PID_Gain(&telemetry_tx_buf[0], 5, p_6_1, p_6_2, p_6_3, p_6_4);
			                  HAL_UART_Transmit(&huart2, &telemetry_tx_buf[0], 20, 10);
			                  break;
			              }
			  }
		  }
	  }

	  if(tim7_20ms_flag == 1 && tim7_100ms_flag != 1)
	  {
		  tim7_20ms_flag = 0;
		  Encode_Packet1(&telemetry_tx_buf[0]);
		  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 20);
	  }
	  else if(tim7_20ms_flag == 1 && tim7_100ms_flag == 1)
	  {
		  tim7_20ms_flag = 0;
		  tim7_100ms_flag = 0;
		  Encode_Packet1(&telemetry_tx_buf[0]);
		  Encode_Packet2(&telemetry_tx_buf[20]);
		  HAL_UART_Transmit_IT(&huart2, &telemetry_tx_buf[0], 40);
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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

/**
  * @brief TIM7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{

  /* USER CODE BEGIN TIM7_Init 0 */

  /* USER CODE END TIM7_Init 0 */

  LL_TIM_InitTypeDef TIM_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM7);

  /* TIM7 interrupt Init */
  NVIC_SetPriority(TIM7_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(TIM7_IRQn);

  /* USER CODE BEGIN TIM7_Init 1 */

  /* USER CODE END TIM7_Init 1 */
  TIM_InitStruct.Prescaler = 41999;
  TIM_InitStruct.CounterMode = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct.Autoreload = 1;
  LL_TIM_Init(TIM7, &TIM_InitStruct);
  LL_TIM_EnableARRPreload(TIM7);
  LL_TIM_SetTriggerOutput(TIM7, LL_TIM_TRGO_RESET);
  LL_TIM_DisableMasterSlaveMode(TIM7);
  /* USER CODE BEGIN TIM7_Init 2 */

  /* USER CODE END TIM7_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	static unsigned char cnt = 0;

	if(huart->Instance == USART2)
	{
		HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);

		switch(cnt)
		{
		case 0:
			if(uart2_rx_data == 0x46) // ESKİSİ : 0x47
			{
				telemetry_rx_buf[cnt] = uart2_rx_data;
				cnt++;
			}
			break;
		case 1:
			if(uart2_rx_data == 0x43) // ESKİSİ : 0x53
			{
				telemetry_rx_buf[cnt] = uart2_rx_data;
				cnt++;
			}
			else
				cnt = 0;
			break;
		case 19:
			telemetry_rx_buf[cnt] = uart2_rx_data;
			cnt = 0;
			telemetry_rx_cplt_flag = 1;
			break;
		default:
			telemetry_rx_buf[cnt] = uart2_rx_data;
			cnt++;
			break;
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
