#include "BSP_Breathing_Light.h"
led_breath_t g_led_breath;
Led_Callback_t g_led_Callback = NULL;

// 获取寄存器的ARR和CCRX
static void Led_SyncReg()
{
  // 获取ARR值用于计算占空比
  g_led_breath.reg.breath_duty_max = (uint16_t)__HAL_TIM_GET_AUTORELOAD(g_led_breath.htim);
  // 获取CCR值用于计算占空比
  g_led_breath.reg.breath_duty = (uint16_t)__HAL_TIM_GET_COMPARE(g_led_breath.htim, g_led_breath.channel);
}

// 亮度值到CCR值的线性映射
// Bri在 [min_Bri, max_Bri] 映射到 CCR [0, ARR]
// 返回实际应该设置的CCR值
static uint16_t Led_BriToDuty(uint16_t bri)
{
  if (bri < g_led_breath.breath.min_Bri)
    bri = g_led_breath.breath.min_Bri;
  if (bri > g_led_breath.breath.max_Bri)
    bri = g_led_breath.breath.max_Bri;


  // CCR [0, ARR]的区间相当于硬件坐标系
  // Bri在 [min_Bri, max_Bri]相当于亮度坐标系
  // 先算出在亮度坐标系里面Bri在其中的百分比

  uint16_t span = g_led_breath.breath.max_Bri - g_led_breath.breath.min_Bri;
  if (span == 0)
    return g_led_breath.reg.breath_duty_max;

  // 亮度坐标系里面亮度的偏移百分比
  uint32_t bri_offset = (uint32_t)(bri - g_led_breath.breath.min_Bri);
  float bri_duty = (float)bri_offset / (float)span;

  // 偏移百分比乘硬件坐标系即为CCR
  // 加0.5使其四舍五入
  uint32_t duty = (uint32_t)(bri_duty * (float)g_led_breath.reg.breath_duty_max + 0.5f);

  return (uint16_t)duty;
}

// 吧bri换算成CCR的值写入并且回调告诉上层
static void Led_Apply()
{
  g_led_breath.reg.breath_duty = Led_BriToDuty(g_led_breath.breath.Bri);
  __HAL_TIM_SET_COMPARE(g_led_breath.htim,
                        g_led_breath.channel,
                        g_led_breath.reg.breath_duty);

  if (g_led_Callback)
    g_led_Callback(g_led_breath.breath.Bri);
}

void BSP_Breath_LED_Init(TIM_HandleTypeDef* htim, uint32_t channel, Led_Callback_t cb)
{
  g_led_breath.htim = htim;
  g_led_breath.channel = channel;
  Led_SyncReg();

  g_led_breath.breath.Bri = 0;
  g_led_breath.breath.led_mode = LED_MODE_OFF;
  g_led_breath.breath.max_Bri = g_led_breath.reg.breath_duty_max;
  g_led_breath.breath.min_Bri = 0;

  // 设置CCR寄存器默认为0
  g_led_breath.reg.breath_duty = 0;
  __HAL_TIM_SET_COMPARE(htim, channel, 0);
  // 开启定时器中断
  HAL_TIM_PWM_Start_IT(htim, channel);

  // 需要设置回调，因为需要通知上层已经写入
  g_led_Callback = cb;
}

void BSP_Breath_LED_SetBrightness(float brightness)
{
  if (brightness < 0.0f)
    brightness = 0.0f;
  if (brightness > 1.0f)
    brightness = 1.0f;

  // 要让亮度在区间内线性递增，先算出插值，亮度值就等于brightness乘差值再加上最小值就是
  float span = (float)(g_led_breath.breath.max_Bri - g_led_breath.breath.min_Bri);
  g_led_breath.breath.Bri = (uint16_t)(g_led_breath.breath.min_Bri + brightness * span);

  Led_Apply();
}

void BSP_Breath_LED_Set_Mode(led_mode_t mode)
{
  g_led_breath.breath.led_mode = mode;

  switch (mode)
  {
  // 关闭时输出最小亮度
  case LED_MODE_OFF:
    g_led_breath.breath.Bri = g_led_breath.breath.min_Bri;
    Led_Apply();
    break;

  // 开启时输出最大亮度
  case LED_MODE_ON:
    g_led_breath.breath.Bri = g_led_breath.breath.max_Bri;
    Led_Apply();
    break;

  // 呼吸时用其他函数控制
  case LED_MODE_BREATH:
    // 驱动只记录模式位，呼吸曲线由上层调用 Led_SetBrightness() 驱动
    break;
  }
}

// 调整当前亮度
void Led_SetBriRange(uint16_t min_bri, uint16_t max_bri)
{
  if (min_bri > max_bri)
    return;

  g_led_breath.breath.min_Bri = min_bri;
  g_led_breath.breath.max_Bri = max_bri;

  // 当前亮度重新限幅
  Led_Apply();
}

// 获取当前亮度值
uint16_t Led_GetBri()
{
  return g_led_breath.breath.Bri;
}


// 获取当前CCR值
uint16_t Led_GetDuty()
{
  return (uint16_t)__HAL_TIM_GET_COMPARE(g_led_breath.htim, g_led_breath.channel);
}
