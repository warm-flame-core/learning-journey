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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "BSP_WS2812B.h"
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
TIM_HandleTypeDef htim3;
DMA_HandleTypeDef hdma_tim3_ch3;

/* USER CODE BEGIN PV */
// 1. 定义 3x3 蛇形路径坐标 (共9个点)
const uint8_t snake_x[9] = {0, 0, 0, 1, 1, 1, 2, 2, 2};
const uint8_t snake_y[9] = {0, 1, 2, 2, 1, 0, 0, 1, 2};

// 定义 9 种颜色，分别对应蛇形路径上的9个位置
const rgb_t snake_colors[9] = {
    {RED_R, RED_G, RED_B},             // 红
    {ORANGE_R, ORANGE_G, ORANGE_B},    // 橙
    {YELLOW_R, YELLOW_G, YELLOW_B},    // 黄
    {GREEN_R, GREEN_G, GREEN_B},       // 绿
    {CYAN_R, CYAN_G, CYAN_B},          // 青
    {BLUE_R, BLUE_G, BLUE_B},          // 蓝
    {PURPLE_R, PURPLE_G, PURPLE_B},    // 紫
    {MAGENTA_R, MAGENTA_G, MAGENTA_B}, // 品红
    {WHITE_R, WHITE_G, WHITE_B}        // 白
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_TIM3_Init(void);
/* USER CODE BEGIN PFP */
void Get_Rainbow_Color(uint8_t hue, rgb_t* color);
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

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  BSP_WS2812B_Init(&htim3);
  BSP_WS2812B_Reset_Color();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  // int color_offset = 0; // 颜色偏移量
  uint8_t hue_offset = 0; // 全局色相偏移量 (0~255)
  while (1)
  {
    // 遍历 9 个位置，实现蛇形移动
    for (int i = 0; i < 9; i++)
    {
      BSP_WS2812B_Reset_Color(); // 每一帧先清屏

      // ==========================================
      // 1. 绘制蛇头 (当前位置)
      // ==========================================
      // 让色相随着时间（hue_offset）和位置（i*20）双重变化
      // 这样每个位置的灯珠颜色都不一样，且整体在流动
      uint8_t head_hue = hue_offset + (i * 20);
      rgb_t head_color;
      Get_Rainbow_Color(head_hue, &head_color);
      BSP_WS2812B_Set_Color(snake_x[i], snake_y[i], head_color);

      // ==========================================
      // 2. 绘制蛇身 (拖尾效果：前一个位置，亮度 1/4)
      // ==========================================
      int prev1 = (i - 1 + 9) % 9;
      uint8_t body_hue = hue_offset + (prev1 * 20);
      rgb_t body_color;
      Get_Rainbow_Color(body_hue, &body_color);
      body_color.r /= 4;
      body_color.g /= 4;
      body_color.b /= 4;
      BSP_WS2812B_Set_Color(snake_x[prev1], snake_y[prev1], body_color);

      // ==========================================
      // 3. 绘制蛇尾 (拖尾效果：前前一个位置，亮度 1/16)
      // ==========================================
      int prev2 = (i - 2 + 9) % 9;
      uint8_t tail_hue = hue_offset + (prev2 * 20);
      rgb_t tail_color;
      Get_Rainbow_Color(tail_hue, &tail_color);
      tail_color.r /= 16;
      tail_color.g /= 16;
      tail_color.b /= 16;
      BSP_WS2812B_Set_Color(snake_x[prev2], snake_y[prev2], tail_color);

      // ==========================================
      // 4. 提交显示
      // ==========================================
      BSP_Convert_RBG_To_Pluse();
      BSP_WS2812B_Refresh();
      BSP_WS2812B_Wait_DMA_Done();

      HAL_Delay(200); // 蛇移动的速度 (100ms)
    }

    // 走完一圈，将色相基准点向前推进，实现下一圈的变色
    // 每次推进 15，色环会平滑转动。255 是一圈
    hue_offset += 15;
    // // 遍历 9 个位置，实现蛇形移动
    // for (int i = 0; i < 9; i++)
    // {
    //   BSP_WS2812B_Reset_Color();

    //   // 蛇头的颜色随着偏移量改变 (利用取模运算循环使用颜色)
    //   // 假设你定义了一个包含所有 48 种颜色的数组 palette[48]
    //   // rgb_t head_color = palette[(i + color_offset) % 48];

    //   // 这里我们为了演示，直接让色相/通道发生偏移
    //   rgb_t head_color = {(uint8_t)(color_offset * 5), (uint8_t)(255 - color_offset * 5), 128};

    //   BSP_WS2812B_Set_Color(snake_x[i], snake_y[i], head_color);

    //   BSP_Convert_RBG_To_Pluse();
    //   BSP_WS2812B_Refresh();
    //   BSP_WS2812B_Wait_DMA_Done();

    //   HAL_Delay(100);
    // }
    // color_offset = (color_offset + 1) % 48; // 每一圈换一种颜色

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
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{
  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 64;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);
}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{
  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef* htim)
{
  if (htim == &htim3)
  {
    BSP_WS2812B_DMA_Pluse_Cplt();
  }
}
void Get_Rainbow_Color(uint8_t hue, rgb_t* color)
{
  if (hue < 85)
  {
    // 渐变：红 -> 绿
    color->r = 255 - hue * 3;
    color->g = hue * 3;
    color->b = 0;
  }
  else if (hue < 170)
  {
    // 渐变：绿 -> 蓝
    hue -= 85;
    color->r = 0;
    color->g = 255 - hue * 3;
    color->b = hue * 3;
  }
  else
  {
    // 渐变：蓝 -> 红
    hue -= 170;
    color->r = hue * 3;
    color->g = 0;
    color->b = 255 - hue * 3;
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
void assert_failed(uint8_t* file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
