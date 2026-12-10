#include "App_IC_Test.h"
TIM_HandleTypeDef* g_htim_key = NULL;


static void KeyPressCallBack(uint8_t keyid, key_state_t state)
{
  if (state == KEY_STATE_PRESS)
  {
    switch (keyid)
    {
    case 0:
      HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_8);
      break;
    case 1:
      HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_9);
      break;
    case 2:
      HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_10);
      break;
    case 3:
      HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_11);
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

void App_Setup(TIM_HandleTypeDef* tim)
{
  g_htim_key = tim;

  Key_Init(KeyPressCallBack);


  HAL_TIM_Base_Start_IT(g_htim_key);
}

void App_LoopOnce()
{
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
  if (htim == g_htim_key)
  {
    Key_Scan();
  }
}
