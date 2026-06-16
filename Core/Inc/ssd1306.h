/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : ssd1306.h
  * @brief          : SSD1306 OLED驱动头文件
  *                   适用于128x64 I2C OLED屏幕
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SSD1306_H__
#define __SSD1306_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* SSD1306 I2C地址 (通常为0x3C, 部分模块为0x3D) */
#define SSD1306_I2C_ADDR    0x3C

/* OLED尺寸定义 */
#define SSD1306_WIDTH       128
#define SSD1306_HEIGHT      64
#define SSD1306_PAGES       8       /* 64 / 8 = 8页 */

/* 函数原型 ------------------------------------------------------------------*/

/**
  * @brief  初始化SSD1306 OLED屏幕
  */
void SSD1306_Init(void);

/**
  * @brief  发送命令到SSD1306
  * @param  cmd: 命令字节
  */
void SSD1306_WriteCmd(uint8_t cmd);

/**
  * @brief  发送数据到SSD1306
  * @param  data: 数据字节
  */
void SSD1306_WriteData(uint8_t data);

/**
  * @brief  设置光标位置(页寻址模式)
  * @param  page:   页地址 (0~7)
  * @param  column: 列地址 (0~127)
  */
void SSD1306_SetCursor(uint8_t page, uint8_t column);

/**
  * @brief  清屏(全黑)
  */
void SSD1306_Clear(void);

/**
  * @brief  全屏填充(全白)
  */
void SSD1306_Fill(void);

/**
  * @brief  显示一个字节的垂直数据
  * @param  x: 列坐标 (0~127)
  * @param  page: 页坐标 (0~7)
  * @param  data: 8像素垂直数据
  */
void SSD1306_DrawByte(uint8_t x, uint8_t page, uint8_t data);

/**
  * @brief  显示位图图片
  * @param  bitmap: 指向位图数据的指针 (大小应为 128*64/8 = 1024 字节)
  */
void SSD1306_DrawBitmap(const uint8_t *bitmap);

/**
  * @brief  刷新整个屏幕 (内存写入模式)
  * @param  buffer: 显存缓冲区指针 (大小应为 1024 字节)
  */
void SSD1306_Refresh(const uint8_t *buffer);

/**
  * @brief  开启OLED显示
  */
void SSD1306_DisplayOn(void);

/**
  * @brief  关闭OLED显示
  */
void SSD1306_DisplayOff(void);

#ifdef __cplusplus
}
#endif

#endif /* __SSD1306_H__ */
