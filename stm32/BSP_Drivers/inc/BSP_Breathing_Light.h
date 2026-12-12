#ifndef __BSP_BREATHING_LIGHT_H
#define __BSP_BREATHING_LIGHT_H // 防止头文件多次包含

#ifdef __cplusplus
extern "C"
{ // 用C语言编译
#endif

#include "stm32f1xx_hal.h"

  typedef enum
  {
    LED_MODE_OFF = 0,
    LED_MODE_ON,
    LED_MODE_BREATH
  } led_mode_t;


  // 呼吸相关寄存器
  typedef struct
  {
    uint16_t breath_duty_max; // 当前定时器ARR计数器上限
    uint16_t breath_duty;     // 当前定时器对应通道的CCR值
  } led_tim_reg_t;

  // 呼吸灯参数
  typedef struct
  {
    uint16_t min_Bri;    // 最小亮度
    uint16_t max_Bri;    // 最大亮度
    uint16_t Bri;        // 当前亮度
    led_mode_t led_mode; // 呼吸灯模式
  } led_breath_cfg_t;

  // 呼吸灯配置结构体
  typedef struct
  {
    TIM_HandleTypeDef* htim; // 呼吸灯定时器
    uint32_t channel;        // 呼吸灯定时器通道
    led_tim_reg_t reg;
    led_breath_cfg_t breath;
  } led_breath_t;

  typedef void (*Led_Callback_t)(uint16_t bri);

  void BSP_Breath_LED_Init(TIM_HandleTypeDef* htim, uint32_t channel, Led_Callback_t cb);

  void BSP_Breath_LED_SetBrightness(float brightness);

  void BSP_Breath_LED_Set_Mode(led_mode_t mode);

  // 调整当前亮度
  void Led_SetBriRange(uint16_t min_bri, uint16_t max_bri);

  // 获取当前亮度值
  uint16_t Led_GetBri();


  // 获取当前CCR值
  uint16_t Led_GetDuty();

#ifdef __cplusplus
}
#endif

#endif
