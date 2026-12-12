#ifndef __App_IC_TEST_H
#define __App_IC_TEST_H // 防止头文件多次包含

#ifdef __cplusplus
extern "C"
{ // 用C语言编译
#endif

#include <stdbool.h>
#include "stm32f1xx_hal.h"
#include "BSP_LED.h"
#include "BSP_Key.h"
#include "BSP_Usart_Redir.h"
#include "BSP_Breathing_Light.h"

#define SPEED 0.034f // 声速
#define LIMIT_DOWN 2.0f
#define LIMIT_UP 400.0f
#define WARNING_LIMIT 10.0f

#define BRI_NEAR_CM 10.0f // 10cm 以内最亮
#define BRI_FAR_CM 40.0f  // 40cm 以外最暗

  typedef struct app_configure
  {
    bool is_ultrasonic_ranging_enble; // 超声波是否开启
    bool is_usart_enable;             // 串口打印是否开启
    bool is_warning_enable;           // 是否高亮LED告警
    bool is_breath_warning_enble;     // 是否映射呼吸灯距离
  } app_configure_t;


  typedef struct app_handler
  {
    TIM_HandleTypeDef* htim_trigger;
    TIM_HandleTypeDef* htim_key;
    TIM_HandleTypeDef* htim_ic;
    UART_HandleTypeDef* huart;
    app_configure_t configure;
    bool is_init;
  } app_handler_t;

  typedef struct app_measure
  {
    uint32_t rising_time;
    uint32_t falling_time;
    bool measure_done;
    float distance_cm;
  } app_measure_t;


  void App_Setup(TIM_HandleTypeDef* htim_trigger, TIM_HandleTypeDef* htim_key, TIM_HandleTypeDef* htim_ic, UART_HandleTypeDef* huart);

  void App_LoopOnce();

#ifdef __cplusplus
}
#endif

#endif
