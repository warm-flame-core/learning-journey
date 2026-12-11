#include "App_IC_Test.h"

volatile static app_handler_t g_app_handler;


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

void Trigger_10us_Pulse()
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
  // 开始tim7计时
  HAL_TIM_Base_Start_IT(g_app_handler.htim_trigger);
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

  // 初始化串口
  BSP_Usart_Init(g_app_handler.huart);

  // 初始化按键
  Key_Init(KeyPressCallBack);

  // 开启按键扫描
  HAL_TIM_Base_Start_IT(g_app_handler.htim_key);
  g_app_handler.is_init = true;
}

void App_LoopOnce()
{
  HAL_Delay(1000);
  printf("is_ultrasonic_ranging_enble: %d, is_usart_enable: %d, is_warning_enable: %d\n",
         g_app_handler.configure.is_ultrasonic_ranging_enble,
         g_app_handler.configure.is_usart_enable,
         g_app_handler.configure.is_warning_enable);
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
