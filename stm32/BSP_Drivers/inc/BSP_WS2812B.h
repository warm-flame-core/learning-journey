#ifndef __BSP_WS2812B_H
#define __BSP_WS2812B_H // 防止头文件多次包含

#ifdef __cplusplus
extern "C"
{ // 用C语言编译
#endif
#include <stm32f1xx_hal.h>
#include <stdbool.h>

// 一些常见颜色定义
/* ==================== 48 种测试颜色定义 ==================== */

/* 1. 红色 */
#define RED_R 255 // 红色 R 分量
#define RED_G 0   // 红色 G 分量
#define RED_B 0   // 红色 B 分量

/* 2. 绿色 */
#define GREEN_R 0   // 绿色 R 分量
#define GREEN_G 255 // 绿色 G 分量
#define GREEN_B 0   // 绿色 B 分量

/* 3. 蓝色 */
#define BLUE_R 0   // 蓝色 R 分量
#define BLUE_G 0   // 蓝色 G 分量
#define BLUE_B 255 // 蓝色 B 分量

/* 4. 白色 */
#define WHITE_R 255 // 白色 R 分量
#define WHITE_G 255 // 白色 G 分量
#define WHITE_B 255 // 白色 B 分量

/* 5. 黑色 */
#define BLACK_R 0 // 黑色 R 分量
#define BLACK_G 0 // 黑色 G 分量
#define BLACK_B 0 // 黑色 B 分量

/* 6. 黄色 */
#define YELLOW_R 255 // 黄色 R 分量
#define YELLOW_G 255 // 黄色 G 分量
#define YELLOW_B 0   // 黄色 B 分量

/* 7. 青色 */
#define CYAN_R 0   // 青色 R 分量
#define CYAN_G 255 // 青色 G 分量
#define CYAN_B 255 // 青色 B 分量

/* 8. 品红色 */
#define MAGENTA_R 255 // 品红色 R 分量
#define MAGENTA_G 0   // 品红色 G 分量
#define MAGENTA_B 255 // 品红色 B 分量

/* 9. 橙色 */
#define ORANGE_R 255 // 橙色 R 分量
#define ORANGE_G 165 // 橙色 G 分量
#define ORANGE_B 0   // 橙色 B 分量

/* 10. 紫色 */
#define PURPLE_R 128 // 紫色 R 分量
#define PURPLE_G 0   // 紫色 G 分量
#define PURPLE_B 128 // 紫色 B 分量

/* 11. 粉色 */
#define PINK_R 255 // 粉色 R 分量
#define PINK_G 192 // 粉色 G 分量
#define PINK_B 203 // 粉色 B 分量

/* 12. 棕色 */
#define BROWN_R 165 // 棕色 R 分量
#define BROWN_G 42  // 棕色 G 分量
#define BROWN_B 42  // 棕色 B 分量

/* 13. 灰色 */
#define GRAY_R 128 // 灰色 R 分量
#define GRAY_G 128 // 灰色 G 分量
#define GRAY_B 128 // 灰色 B 分量

/* 14. 浅灰色 */
#define LIGHT_GRAY_R 211 // 浅灰色 R 分量
#define LIGHT_GRAY_G 211 // 浅灰色 G 分量
#define LIGHT_GRAY_B 211 // 浅灰色 B 分量

/* 15. 深灰色 */
#define DARK_GRAY_R 169 // 深灰色 R 分量
#define DARK_GRAY_G 169 // 深灰色 G 分量
#define DARK_GRAY_B 169 // 深灰色 B 分量

/* 16. 青柠绿 */
#define LIME_R 0   // 青柠绿 R 分量
#define LIME_G 255 // 青柠绿 G 分量
#define LIME_B 0   // 青柠绿 B 分量

/* 17. 藏青色 */
#define NAVY_R 0   // 藏青色 R 分量
#define NAVY_G 0   // 藏青色 G 分量
#define NAVY_B 128 // 藏青色 B 分量

/* 18. 水鸭色 */
#define TEAL_R 0   // 水鸭色 R 分量
#define TEAL_G 128 // 水鸭色 G 分量
#define TEAL_B 128 // 水鸭色 B 分量

/* 19. 橄榄色 */
#define OLIVE_R 128 // 橄榄色 R 分量
#define OLIVE_G 128 // 橄榄色 G 分量
#define OLIVE_B 0   // 橄榄色 B 分量

/* 20. 栗色 */
#define MAROON_R 128 // 栗色 R 分量
#define MAROON_G 0   // 栗色 G 分量
#define MAROON_B 0   // 栗色 B 分量

/* 21. 银色 */
#define SILVER_R 192 // 银色 R 分量
#define SILVER_G 192 // 银色 G 分量
#define SILVER_B 192 // 银色 B 分量

/* 22. 金色 */
#define GOLD_R 255 // 金色 R 分量
#define GOLD_G 215 // 金色 G 分量
#define GOLD_B 0   // 金色 B 分量

/* 23. 天蓝色 */
#define SKY_BLUE_R 135 // 天蓝色 R 分量
#define SKY_BLUE_G 206 // 天蓝色 G 分量
#define SKY_BLUE_B 235 // 天蓝色 B 分量

/* 24. 皇家蓝 */
#define ROYAL_BLUE_R 65  // 皇家蓝 R 分量
#define ROYAL_BLUE_G 105 // 皇家蓝 G 分量
#define ROYAL_BLUE_B 225 // 皇家蓝 B 分量

/* 25. 靛蓝色 */
#define INDIGO_R 75  // 靛蓝色 R 分量
#define INDIGO_G 0   // 靛蓝色 G 分量
#define INDIGO_B 130 // 靛蓝色 B 分量

/* 26. 紫罗兰色 */
#define VIOLET_R 238 // 紫罗兰色 R 分量
#define VIOLET_G 130 // 紫罗兰色 G 分量
#define VIOLET_B 238 // 紫罗兰色 B 分量

/* 27. 绿松石色 */
#define TURQUOISE_R 64  // 绿松石色 R 分量
#define TURQUOISE_G 224 // 绿松石色 G 分量
#define TURQUOISE_B 208 // 绿松石色 B 分量

/* 28. 水绿色 */
#define AQUA_R 0   // 水绿色 R 分量
#define AQUA_G 255 // 水绿色 G 分量
#define AQUA_B 255 // 水绿色 B 分量

/* 29. 珊瑚色 */
#define CORAL_R 255 // 珊瑚色 R 分量
#define CORAL_G 127 // 珊瑚色 G 分量
#define CORAL_B 80  // 珊瑚色 B 分量

/* 30. 鲑鱼色 */
#define SALMON_R 250 // 鲑鱼色 R 分量
#define SALMON_G 128 // 鲑鱼色 G 分量
#define SALMON_B 114 // 鲑鱼色 B 分量

/* 31. 番茄色 */
#define TOMATO_R 255 // 番茄色 R 分量
#define TOMATO_G 99  // 番茄色 G 分量
#define TOMATO_B 71  // 番茄色 B 分量

/* 32. 橙红色 */
#define ORANGE_RED_R 255 // 橙红色 R 分量
#define ORANGE_RED_G 69  // 橙红色 G 分量
#define ORANGE_RED_B 0   // 橙红色 B 分量

/* 33. 深橙色 */
#define DARK_ORANGE_R 255 // 深橙色 R 分量
#define DARK_ORANGE_G 140 // 深橙色 G 分量
#define DARK_ORANGE_B 0   // 深橙色 B 分量

/* 34. 金菊色 */
#define GOLDEN_R 218 // 金菊色 R 分量
#define GOLDEN_G 165 // 金菊色 G 分量
#define GOLDEN_B 32  // 金菊色 B 分量

/* 35. 小麦色 */
#define WHEAT_R 245 // 小麦色 R 分量
#define WHEAT_G 222 // 小麦色 G 分量
#define WHEAT_B 179 // 小麦色 B 分量

/* 36. 卡其色 */
#define KHAKI_R 240 // 卡其色 R 分量
#define KHAKI_G 230 // 卡其色 G 分量
#define KHAKI_B 140 // 卡其色 B 分量

/* 37. 薰衣草色 */
#define LAVENDER_R 230 // 薰衣草色 R 分量
#define LAVENDER_G 230 // 薰衣草色 G 分量
#define LAVENDER_B 250 // 薰衣草色 B 分量

/* 38. 李子色 */
#define PLUM_R 221 // 李子色 R 分量
#define PLUM_G 160 // 李子色 G 分量
#define PLUM_B 221 // 李子色 B 分量

/* 39. 兰花色 */
#define ORCHID_R 218 // 兰花色 R 分量
#define ORCHID_G 112 // 兰花色 G 分量
#define ORCHID_B 214 // 兰花色 B 分量

/* 40. 亮粉色 */
#define HOT_PINK_R 255 // 亮粉色 R 分量
#define HOT_PINK_G 105 // 亮粉色 G 分量
#define HOT_PINK_B 180 // 亮粉色 B 分量

/* 41. 深粉色 */
#define DEEP_PINK_R 255 // 深粉色 R 分量
#define DEEP_PINK_G 20  // 深粉色 G 分量
#define DEEP_PINK_B 147 // 深粉色 B 分量

/* 42. 猩红色 */
#define CRIMSON_R 220 // 猩红色 R 分量
#define CRIMSON_G 20  // 猩红色 G 分量
#define CRIMSON_B 60  // 猩红色 B 分量

/* 43. 砖红色 */
#define FIREBRICK_R 178 // 砖红色 R 分量
#define FIREBRICK_G 34  // 砖红色 G 分量
#define FIREBRICK_B 34  // 砖红色 B 分量

/* 44. 暗红色 */
#define DARK_RED_R 139 // 暗红色 R 分量
#define DARK_RED_G 0   // 暗红色 G 分量
#define DARK_RED_B 0   // 暗红色 B 分量

/* 45. 森林绿 */
#define FOREST_GREEN_R 34  // 森林绿 R 分量
#define FOREST_GREEN_G 139 // 森林绿 G 分量
#define FOREST_GREEN_B 34  // 森林绿 B 分量

/* 46. 海绿色 */
#define SEA_GREEN_R 46  // 海绿色 R 分量
#define SEA_GREEN_G 139 // 海绿色 G 分量
#define SEA_GREEN_B 87  // 海绿色 B 分量

/* 47. 春绿色 */
#define SPRING_GREEN_R 0   // 春绿色 R 分量
#define SPRING_GREEN_G 255 // 春绿色 G 分量
#define SPRING_GREEN_B 127 // 春绿色 B 分量

/* 48. 薄荷色 */
#define MINT_R 189 // 薄荷色 R 分量
#define MINT_G 252 // 薄荷色 G 分量
#define MINT_B 201 // 薄荷色 B 分量

// 0码和1码的定义，
#define BIT0_PULSE 21
#define BIT1_PULSE 43
#define RESET_PULSE 0

// 全彩LED灯的个数和排列
#define ROWS 3
#define COLS 3

#define RESET_COUT 100

  // 暴露给用户的单个颜色结构体
  typedef struct
  {
    uint8_t r;
    uint8_t g;
    uint8_t b;
  } rgb_t;

  // 暴露给用户的灯组
  typedef struct
  {
    rgb_t leds[ROWS][COLS];
  } rgb_led_group_t;

  // 单个颜色的归零码
  typedef struct
  {
    uint16_t green_ccr_pluse[8];
    uint16_t red_ccr_pluse[8];
    uint16_t blue_ccr_pluse[8];
  } pluse_t;

  // 包含整个灯组的归零码和reset归零码
  typedef struct
  {
    pluse_t leds[ROWS][COLS];
    uint16_t reset[RESET_COUT];
  } pluse_group_t;

  // 把用户的的结构体RGB转化为归零码
  void BSP_Convert_RBG_To_Pluse();

  // 设置单独一个rbg灯到全局的用户灯组变量
  void BSP_WS2812B_Set_Color(uint8_t x, uint8_t y, rgb_t rgb);

  // 复位一组RBG灯组
  void BSP_WS2812B_Reset_Color();

  // 初始化计时器
  void BSP_WS2812B_Init(TIM_HandleTypeDef* htim);

  // 开启设置
  bool BSP_WS2812B_Refresh();

  // 阻塞等待DMA传输完成
  void BSP_WS2812B_Wait_DMA_Done();

  // DMA传输完成的回调
  void BSP_WS2812B_DMA_Pluse_Cplt();

#ifdef __cplusplus
}
#endif

#endif
