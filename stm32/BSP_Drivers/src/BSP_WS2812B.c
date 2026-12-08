#include "BSP_WS2812B.h"

static TIM_HandleTypeDef* ghtim = NULL;
static rgb_led_group_t rgb_led_group = {0};
static pluse_group_t pluse_group = {0};
static volatile bool is_DMA_done = false;

static void BSP_Convert_RBG_To_Pluse_Core(pluse_group_t* pluse_group_dst, rgb_led_group_t* pluse_group_src)
{
  if (!pluse_group_dst || !pluse_group_src)
  {
    return;
  }
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      // 每一个灯
      // 取一个灯的原始数据
      rgb_t rgb = pluse_group_src->leds[i][j];
      // 取一个灯的转化数据
      pluse_t* ppluse = &(pluse_group_dst->leds[i][j]);
      // 对原始数据的每一个比特位转化为归零码
      for (int pos = 0; pos < 8; pos++)
      {
        // 如果对应的一个比特为是1那就用1的归零码，不是那就用0，从高位开始
        ppluse->red_ccr_pluse[pos] = ((rgb.r & (1 << (7 - pos))) != 0) ? BIT1_PULSE : BIT0_PULSE;
        ppluse->green_ccr_pluse[pos] = ((rgb.g & (1 << (7 - pos))) != 0) ? BIT1_PULSE : BIT0_PULSE;
        ppluse->blue_ccr_pluse[pos] = ((rgb.b & (1 << (7 - pos))) != 0) ? BIT1_PULSE : BIT0_PULSE;
        // 因为是直接拿的地址，所以不需要用再赋值进去
      }
    }
  }
  for (int i = 0; i < RESET_COUT; i++)
  {
    pluse_group_dst->reset[i] = RESET_PULSE;
  }
}

void BSP_WS2812B_Set_Color(uint8_t x, uint8_t y, rgb_t rgb)
{
  if (x >= ROWS || y >= COLS)
  {
    return;
  }
  rgb_led_group.leds[x][y].r = rgb.r;
  rgb_led_group.leds[x][y].g = rgb.g;
  rgb_led_group.leds[x][y].b = rgb.b;
}

void BSP_WS2812B_Reset_Color()
{
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      rgb_led_group.leds[i][j].r = 0;
      rgb_led_group.leds[i][j].g = 0;
      rgb_led_group.leds[i][j].b = 0;
    }
  }
}
void BSP_Convert_RBG_To_Pluse()
{
  BSP_Convert_RBG_To_Pluse_Core(&pluse_group, &rgb_led_group);
}

void BSP_WS2812B_Init(TIM_HandleTypeDef* htim)
{
  if (!htim)
    return;
  ghtim = htim;
}

bool BSP_WS2812B_Refresh()
{
  if (ghtim == NULL)
    return false;
  HAL_StatusTypeDef state = HAL_TIM_PWM_Start_DMA(ghtim, TIM_CHANNEL_3, (uint32_t*)&pluse_group, sizeof(pluse_group) / sizeof(uint16_t));
  if (state != HAL_OK)
  {
    return false;
  }
  else
  {
    is_DMA_done = false;
  }
  return true;
}

void BSP_WS2812B_Wait_DMA_Done()
{
  while (!is_DMA_done)
    ;
}

void BSP_WS2812B_DMA_Pluse_Cplt()
{
  is_DMA_done = true;
}
