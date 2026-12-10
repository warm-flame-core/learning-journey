#ifndef __BSP_KEY_H
#define __BSP_KEY_H // 防止头文件多次包含

#ifdef __cplusplus
extern "C"
{ // 用C语言编译
#endif

#include "stm32f1xx_hal.h"


#define KEY_NUM 4

#define KEY0_PORT GPIOG
#define KEY0_PIN GPIO_PIN_10

#define KEY1_PORT GPIOG
#define KEY1_PIN GPIO_PIN_6

#define KEY2_PORT GPIOG
#define KEY2_PIN GPIO_PIN_8

#define KEY3_PORT GPIOG
#define KEY3_PIN GPIO_PIN_7

#define KEY_ACTIVE_LEVERL 0

#define DEBOUNCE_MS 20


  // 按键状态
  typedef enum
  {
    KEY_STATE_PRESS = 0, // 按键按下
    KEY_STATE_RELEASE    // 按键释放
  } key_state_t;

  // 按键句柄
  typedef struct
  {
    key_state_t state;    // 按键状态
    uint16_t debouncecnt; // 消抖计数器
  } key_t;

  // 按键事件的回调函数指针
  typedef void (*KeyCallBack_t)(uint8_t key_id, key_state_t state);

  // 按键初始化
  void Key_Init(KeyCallBack_t cb);

  // 扫描所有按键
  void Key_Scan();

#ifdef __cplusplus
}
#endif

#endif
