#ifndef __App_IC_TEST_H
#define __App_IC_TEST_H // 防止头文件多次包含

#ifdef __cplusplus
extern "C"
{ // 用C语言编译
#endif

#include "stm32f1xx_hal.h"
#include "BSP_LED.h"
#include "BSP_Key.h"

  void App_Setup(TIM_HandleTypeDef* tim);

  void App_LoopOnce();

#ifdef __cplusplus
}
#endif

#endif
