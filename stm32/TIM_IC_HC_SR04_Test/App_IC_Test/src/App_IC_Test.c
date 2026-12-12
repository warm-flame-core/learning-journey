#include "App_IC_Test.h"

volatile static app_handler_t g_app_handler;
volatile static app_measure_t g_measure_data;

static void KeyPressCallBack(uint8_t keyid, key_state_t state)
{
  if (state == KEY_STATE_PRESS)
  {
    switch (keyid)
    {
    case 0:
      BSP_LED_TogglePin(LED1);
      g_app_handler.configure.is_ultrasonic_ranging_enble = !g_app_handler.configure.is_ultrasonic_ranging_enble;
      break;
    case 1:
      BSP_LED_TogglePin(LED2);
      g_app_handler.configure.is_usart_enable = !g_app_handler.configure.is_usart_enable;
      break;
    case 2:
      BSP_LED_TogglePin(LED3);
      g_app_handler.configure.is_warning_enable = !g_app_handler.configure.is_warning_enable;
      break;
    case 3:
      BSP_LED_TogglePin(LED4);
      break;

    default:
      break;
    }
  }
  else if (state == KEY_STATE_RELEASE)
  {
  }
  else
  {
  }
}

static void Ultrasonic_Calc_Distance()
{
  if (g_measure_data.measure_done)
  {
    uint32_t pulse_width_us = g_measure_data.falling_time - g_measure_data.rising_time;
    g_measure_data.distance_cm = (pulse_width_us * SPEED) / 2.0f;
    if (g_measure_data.distance_cm > LIMIT_UP || g_measure_data.distance_cm < LIMIT_DOWN)
    {
      g_measure_data.distance_cm = 0.0f;
    }
  }
}

static void Mersure_Start_Reset()
{
  g_measure_data.measure_done = false;
  g_measure_data.distance_cm = 0.0f;
  g_measure_data.falling_time = 0;
  g_measure_data.rising_time = 0;
}

void Trigger_10us_Pulse()
{
  // 重置上一次测量标志位
  Mersure_Start_Reset();
  // 测量距离的计数器要归零，放置计算距离的时候溢出
  __HAL_TIM_SET_COUNTER(g_app_handler.htim_ic, 0);
  // 发送10us开始脉冲
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
  // 开始tim7计时
  HAL_TIM_Base_Start_IT(g_app_handler.htim_trigger);
}


static void Print_Distance_Log()
{
  if (g_measure_data.distance_cm < LIMIT_DOWN)
    return;

  printf(">>> 障碍物距离: %.02f cm\n", g_measure_data.distance_cm);
}

static void Warning_LED()
{
  if (g_measure_data.distance_cm < LIMIT_DOWN)
    return;
  if (g_measure_data.distance_cm < WARNING_LIMIT) // 距离太近
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET); // 点亮高亮LED
  }
  else
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
  }
}

void App_Setup(TIM_HandleTypeDef* htim_trigger, TIM_HandleTypeDef* htim_key, TIM_HandleTypeDef* htim_ic, UART_HandleTypeDef* huart)
{
  if (!htim_trigger || !htim_key || !htim_ic || !huart)
    return;
  g_app_handler.htim_trigger = htim_trigger;
  g_app_handler.htim_ic = htim_ic;
  g_app_handler.htim_key = htim_key;
  g_app_handler.huart = huart;

  g_app_handler.configure.is_ultrasonic_ranging_enble = false;
  g_app_handler.configure.is_usart_enable = false;
  g_app_handler.configure.is_warning_enable = false;

  g_measure_data.distance_cm = 0.0f;
  g_measure_data.falling_time = 0;
  g_measure_data.falling_time = 0;
  g_measure_data.measure_done = true;


  // 初始化串口
  BSP_Usart_Init(g_app_handler.huart);

  // 初始化按键
  Key_Init(KeyPressCallBack);

  // 开启按键扫描
  HAL_TIM_Base_Start_IT(g_app_handler.htim_key);

  // 开启超声波输入
  HAL_TIM_IC_Start_IT(g_app_handler.htim_ic, TIM_CHANNEL_3);
  HAL_TIM_IC_Start_IT(g_app_handler.htim_ic, TIM_CHANNEL_4);

  g_app_handler.is_init = true;
}

void App_LoopOnce()
{
  if (g_app_handler.is_init)
    return;

  // 根据配置执行
  if (g_app_handler.configure.is_ultrasonic_ranging_enble)
  {
    // 测量超声波测距
    Trigger_10us_Pulse();
    HAL_Delay(30);

    if (g_measure_data.measure_done)
    {
      // 打印数据
      if (g_app_handler.configure.is_usart_enable)
      {
        Print_Distance_Log();
      }
      if (g_app_handler.configure.is_warning_enable)
      {
        Warning_LED();
      }
    }
  }
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
  if (htim == g_app_handler.htim_key)
  {
    Key_Scan();
  }
  if (htim == g_app_handler.htim_trigger)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
    // 按需开启TIM7，到这里就需要关闭TIM7
    HAL_TIM_Base_Stop_IT(g_app_handler.htim_trigger);
  }
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef* htim)
{
  if (htim == g_app_handler.htim_ic)
  {
    if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
    {
      g_measure_data.rising_time = HAL_TIM_ReadCapturedValue(g_app_handler.htim_ic, TIM_CHANNEL_3);
    }
    else if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
    {
      g_measure_data.falling_time = HAL_TIM_ReadCapturedValue(g_app_handler.htim_ic, TIM_CHANNEL_4);
      // 因为回调很快，如果说下降沿获取成功那就说明已经测量完成了
      g_measure_data.measure_done = true;
      // 距离测量
      Ultrasonic_Calc_Distance();
    }
    else
    {
    }
  }
}
