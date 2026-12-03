#include "BSP_AT24C02_DMA.h"

eeprom_t at24c02;

static bool BSP_AT24C02_Ready()
{
  if (!at24c02.is_init)
    return false;
  return HAL_OK == HAL_I2C_IsDeviceReady(at24c02.pi2c, at24c02.dev_address, POLL_RETYIES, POLL_TIME_MS);
}

bool BSP_AT24C02_Init(I2C_HandleTypeDef* i2c)
{
  if (!i2c)
    return false;
  at24c02.pi2c = i2c;
  at24c02.dev_address = DEV_ADDRESS << 1;
  at24c02.page_size = PAGE_SIZE;
  at24c02.is_init = false;
  // 初始化中断标志位
  at24c02.status = EEPROM_IDLE;
  at24c02.buffer = NULL;
  at24c02.len = 0;
  at24c02.operator_type = NONE_OPERATOR;
  at24c02.user_callback = NULL;

  if (HAL_OK == HAL_I2C_IsDeviceReady(at24c02.pi2c, at24c02.dev_address, SCAN_RETYIES, SCAN_TIME_MS))
  {
    at24c02.is_init = true;
    at24c02.status = EEPROM_READY;
  }
  return at24c02.is_init;
}


bool BSP_AT24C02_Read_Page_DMA(uint16_t start_address, void* data_out, uint8_t data_len, user_callback_t cb)
{
  if (!at24c02.is_init || !data_out || data_len == 0)
  {
    if (cb)
      cb(false);
    return false;
  }
  if (start_address + data_len > DEV_TOTAL_SIZE)
  {
    if (cb)
      cb(false);
    return false;
  }
  if (at24c02.status == EEPROM_BUSY)
  {
    if (cb)
      cb(false);
    return false;
  }
  at24c02.status = EEPROM_BUSY;
  at24c02.buffer = data_out;
  at24c02.len = data_len;
  at24c02.operator_type = READ_OPERATOR;
  at24c02.user_callback = cb;


  HAL_StatusTypeDef state = HAL_I2C_Mem_Read_DMA(at24c02.pi2c, at24c02.dev_address, start_address, I2C_MEMADD_SIZE_8BIT, data_out, data_len);
  if (state != HAL_OK)
  {
    if (cb)
      cb(false);
    return false;
  }
  return state == HAL_OK;
}

// 单页内写入
bool BSP_AT24C02_Write_Page_DMA(uint16_t start_address, void* data_in, uint8_t data_len, user_callback_t cb)
{
  if (!at24c02.is_init || !data_in || data_len == 0)
  {
    if (cb)
      cb(false);
    return false;
  }
  // 检查跨页写入
  uint16_t page_num = start_address / at24c02.page_size;
  uint16_t page_offset = start_address % at24c02.page_size;
  if (page_offset + data_len > at24c02.page_size)
  {
    if (cb)
      cb(false);
    return false;
  }

  if (at24c02.status == EEPROM_BUSY)
  {
    if (cb)
      cb(false);
    return false;
  }
  at24c02.status = EEPROM_BUSY;
  at24c02.buffer = data_in;
  at24c02.len = data_len;
  at24c02.operator_type = WRITE_OPERATOR;
  at24c02.user_callback = cb;


  HAL_StatusTypeDef state = HAL_I2C_Mem_Write_DMA(at24c02.pi2c, at24c02.dev_address, start_address, I2C_MEMADD_SIZE_8BIT, data_in, data_len);
  if (state != HAL_OK)
  {
    if (cb)
      cb(false);
    return false;
  }

  return true;
}

static Status_t BSP_AT24C02_Status()
{
  return at24c02.status;
}

bool BSP_AT24C02_Wait_Write_Process()
{
  // 当前正在写入 && 通信完成
  if (at24c02.operator_type == WRITE_OPERATOR && BSP_AT24C02_Status() == EEPROM_SUCCESS)
  {
    BSP_AT24C02_Ready();
    at24c02.status = EEPROM_READY;
    return true;
  }
  return false;
}

// 读回调
void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef* hi2c)
{
  if (at24c02.pi2c->Instance == hi2c->Instance)
  {
    if (at24c02.operator_type == READ_OPERATOR)
    {
      at24c02.status = EEPROM_SUCCESS;
      if (at24c02.user_callback)
      {
        at24c02.user_callback(true);
        at24c02.user_callback = NULL;
        at24c02.status = EEPROM_READY;
      }
    }
  }
}

// 写回调
void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef* hi2c)
{
  if (at24c02.pi2c->Instance == hi2c->Instance)
  {
    // BSP_AT24C02_Ready();
    // 此函数内部包含类似HAL_Delay的函数，此函数不能嵌套进其他中断函数内，因为系统滴答的中断优先级过低
    // 会造成互相等待造成互锁
    // 本次因为数据量小，并未出发系统滴答的中断函数
    if (at24c02.operator_type == WRITE_OPERATOR)
    {
      at24c02.status = EEPROM_SUCCESS;
      if (at24c02.user_callback)
      {
        at24c02.user_callback(true);
        at24c02.user_callback = NULL;
      }
    }
  }
}


// 错误回调
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef* hi2c)
{
  if (at24c02.pi2c->Instance == hi2c->Instance)
  {
    at24c02.status = EEPROM_ERROR;
    if (at24c02.user_callback)
    {
      at24c02.user_callback(false);
      at24c02.user_callback = NULL;
    }
  }
}
