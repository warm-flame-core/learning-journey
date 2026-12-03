#ifndef __BSP_AT24C02_H
#define __BSP_AT24C02_H

#ifdef __cpluscplus
extern "C"
{
#endif

#include <stdbool.h>
#include "stm32f1xx_hal.h"

#define DEV_ADDRESS (0x50)   // EEPROM地址
#define PAGE_SIZE (8)        // EEPROM页大小
#define SCAN_RETYIES (2)     // 请求次数
#define SCAN_TIME_MS (5)     // 请求间隔毫秒
#define DEV_TOTAL_SIZE (256) // EEPROM的块大小
#define POLL_RETYIES (10)
#define POLL_TIME_MS (2)

  // 设备状态
  typedef enum
  {
    EEPROM_IDLE = 0, // 空闲没有初始化
    EEPROM_READY,    // 准备就绪
    EEPROM_BUSY,     // 忙
    EEPROM_SUCCESS,  // 成功
    EEPROM_ERROR     // 错误
  } Status_t;

  // 操作类型
  typedef enum
  {
    NONE_OPERATOR = 0,
    READ_OPERATOR,
    WRITE_OPERATOR
  } OperatorType;

  typedef void (*user_callback_t)(bool);

  typedef struct
  {
    I2C_HandleTypeDef* pi2c; // I2C设备句柄指针
    uint16_t dev_address;    // EEPROM的设备地址
    uint8_t page_size;       // EEPROM的页大小
    bool is_init;

    // 中断标志位
    volatile Status_t status;
    uint8_t* buffer;
    uint8_t len;
    volatile OperatorType operator_type; // 操作类型
    user_callback_t user_callback;       // 自定义回调
  } eeprom_t;


  bool BSP_AT24C02_Init(I2C_HandleTypeDef* i2c);
  bool BSP_AT24C02_Read_Page_DMA(uint16_t start_address, void* data_out, uint8_t data_len, user_callback_t cb);
  bool BSP_AT24C02_Write_Page_DMA(uint16_t start_address, void* data_in, uint8_t data_len, user_callback_t cb);
  bool BSP_AT24C02_Wait_Write_Process();


#ifdef __cpluscplus
}
#endif

#endif
