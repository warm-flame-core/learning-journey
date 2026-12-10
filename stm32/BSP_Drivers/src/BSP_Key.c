#include "BSP_Key.h"

volatile key_t keys[KEY_NUM];
volatile KeyCallBack_t g_key_callback = NULL;

void Key_Init(KeyCallBack_t cb)
{
  for (int i = 0; i < KEY_NUM; i++)
  {
    keys[i].state = KEY_STATE_RELEASE;
    keys[i].debouncecnt = 0;
  }
  g_key_callback = cb;
}

// 检测按键的电位状态
static uint8_t ReadKeyLevel(uint8_t key_id)
{
  switch (key_id)
  {
  case 0:
    return HAL_GPIO_ReadPin(KEY0_PORT, KEY0_PIN);
  case 1:
    return HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN);
  case 2:
    return HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN);
  case 3:
    return HAL_GPIO_ReadPin(KEY3_PORT, KEY3_PIN);
  default:
    return 1;
  }
}

void Key_Scan()
{
  for (int index = 0; index < KEY_NUM; index++)
  {
    // 获取按键是否被按下
    uint8_t level = ReadKeyLevel(index);

    // 按下
    if (level == KEY_ACTIVE_LEVERL)
    {
      // 消抖，定时器超时判断次数加1
      if (keys[index].debouncecnt < DEBOUNCE_MS)
      {
        keys[index].debouncecnt++;
      }
      // 判断确实按下了
      if (keys[index].debouncecnt >= DEBOUNCE_MS && keys[index].state == KEY_STATE_RELEASE)
      {
        keys[index].state = KEY_STATE_PRESS;
        if (g_key_callback)
          g_key_callback(index, KEY_STATE_PRESS);
      }
    }
    // 按键弹起 || 消抖后按键松开 || 按键默认状态
    else
    {
      if (keys[index].debouncecnt > 0)
      {
        keys[index].debouncecnt--;
      }
      // 超时等于不代表消抖完了，也有可能按键就是正常状态，所以可以看按键现有状态区分是已经消抖完的抬起还是按键正常状态
      if (keys[index].debouncecnt <= 0 && keys[index].state == KEY_STATE_PRESS)
      {
        keys[index].state = KEY_STATE_RELEASE;
        if (g_key_callback)
          g_key_callback(index, KEY_STATE_RELEASE);
      }
    }
  }
}
