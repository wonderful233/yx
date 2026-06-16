/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : ssd1306.c
  * @brief          : SSD1306 OLED驱动实现 (128x64, I2C)
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "ssd1306.h"
#include "i2c.h"

/* 外部变量 ------------------------------------------------------------------*/
extern I2C_HandleTypeDef hi2c1;

/* 初始化命令序列 ------------------------------------------------------------*/
static const uint8_t SSD1306_InitCmd[] = {
    0xAE,       /* 关闭显示 */
    0x20, 0x00, /* 设置内存寻址模式为水平模式 */
    0xB0,       /* 设置页起始地址 (Page0) */
    0xC8,       /* 设置COM输出扫描方向: 从COM[N-1]到COM0 */
    0x00,       /* 设置低列起始地址 */
    0x10,       /* 设置高列起始地址 */
    0x40,       /* 设置显示起始行 */
    0x81, 0xFF, /* 设置对比度 (0xFF = 最大亮度) */
    0xA1,       /* 设置段重映射: column 127 mapped to SEG0 */
    0xA6,       /* 设置正常显示模式 */
    0xA8, 0x3F, /* 设置多路复用比: 64 */
    0xA4,       /* 禁用整屏显示 (输出跟随RAM内容) */
    0xD3, 0x00, /* 设置显示偏移: 0 */
    0xD5, 0xF0, /* 设置显示时钟分频/振荡频率 */
    0xD9, 0x22, /* 设置预充电周期 */
    0xDA, 0x12, /* 设置COM引脚硬件配置 */
    0xDB, 0x20, /* 设置VCOMH取消选择级别 */
    0x8D, 0x14, /* 启用电荷泵 */
    0xAF        /* 开启显示 */
};

/**
  * @brief  向SSD1306发送一个命令字节
  */
void SSD1306_WriteCmd(uint8_t cmd)
{
    /* 控制字节: 0x00表示接下来是命令 */
    uint8_t buf[2] = {0x00, cmd};
    HAL_I2C_Master_Transmit(&hi2c1, SSD1306_I2C_ADDR << 1, buf, 2, 100);
}

/**
  * @brief  向SSD1306发送一个数据字节
  */
void SSD1306_WriteData(uint8_t data)
{
    /* 控制字节: 0x40表示接下来是数据 */
    uint8_t buf[2] = {0x40, data};
    HAL_I2C_Master_Transmit(&hi2c1, SSD1306_I2C_ADDR << 1, buf, 2, 100);
}

/**
  * @brief  批量发送数据到SSD1306
  * @param  pData: 数据缓冲区指针
  * @param  size:  数据长度
  */
static void SSD1306_WriteMultiData(const uint8_t *pData, uint16_t size)
{
    /*
     * 因为HAL I2C一次最大传输受限制,这里采用拆包方式。
     * 如果I2C支持DMA/中断模式,可改为连续发送。
     * 这里使用轮询方式逐页发送。
     */
    uint8_t buf[129];  /* 1个控制字节 + 最多128个数据字节 */

    while (size > 0)
    {
        uint16_t chunk = (size > 128) ? 128 : size;
        buf[0] = 0x40;  /* 控制字节: 数据模式 */
        for (uint16_t i = 0; i < chunk; i++)
        {
            buf[1 + i] = pData[i];
        }
        HAL_I2C_Master_Transmit(&hi2c1, SSD1306_I2C_ADDR << 1, buf, chunk + 1, 1000);
        pData += chunk;
        size  -= chunk;
    }
}

/**
  * @brief  初始化SSD1306 OLED屏幕
  */
void SSD1306_Init(void)
{
    /* 发送初始化命令序列 */
    for (uint8_t i = 0; i < sizeof(SSD1306_InitCmd); i++)
    {
        SSD1306_WriteCmd(SSD1306_InitCmd[i]);
    }

    /* 清屏 */
    SSD1306_Clear();
}

/**
  * @brief  设置光标位置 (页寻址模式)
  */
void SSD1306_SetCursor(uint8_t page, uint8_t column)
{
    SSD1306_WriteCmd(0xB0 | (page & 0x07));          /* 设置页地址 */
    SSD1306_WriteCmd(0x00 | (column & 0x0F));         /* 设置低列地址 */
    SSD1306_WriteCmd(0x10 | ((column >> 4) & 0x0F));  /* 设置高列地址 */
}

/**
  * @brief  清屏 (全黑)
  */
void SSD1306_Clear(void)
{
    /* 切换到水平寻址模式可以一次填充整个RAM */
    SSD1306_WriteCmd(0x20);  /* 设置内存寻址模式 */
    SSD1306_WriteCmd(0x00);  /* 水平寻址模式 */

    SSD1306_WriteCmd(0x21);  /* 设置列地址范围 */
    SSD1306_WriteCmd(0);     /* 起始列 */
    SSD1306_WriteCmd(127);   /* 结束列 */

    SSD1306_WriteCmd(0x22);  /* 设置页地址范围 */
    SSD1306_WriteCmd(0);     /* 起始页 */
    SSD1306_WriteCmd(7);     /* 结束页 */

    /* 发送全零数据填充1024字节 (128*64/8) */
    for (uint16_t i = 0; i < 1024; i++)
    {
        SSD1306_WriteData(0x00);
    }
}

/**
  * @brief  全屏填充 (全白)
  */
void SSD1306_Fill(void)
{
    SSD1306_WriteCmd(0x20); SSD1306_WriteCmd(0x00);
    SSD1306_WriteCmd(0x21); SSD1306_WriteCmd(0); SSD1306_WriteCmd(127);
    SSD1306_WriteCmd(0x22); SSD1306_WriteCmd(0); SSD1306_WriteCmd(7);

    for (uint16_t i = 0; i < 1024; i++)
    {
        SSD1306_WriteData(0xFF);
    }
}

/**
  * @brief  显示位图图片 (128x64)
  * @param  bitmap: 指向1024字节位图数据的指针
  *         每个字节代表垂直方向8个像素 (低位在上, 高位在下)
  */
void SSD1306_DrawBitmap(const uint8_t *bitmap)
{
    if (bitmap == NULL) return;

    /* 切换到水平寻址模式 */
    SSD1306_WriteCmd(0x20); SSD1306_WriteCmd(0x00);

    /* 设置列地址范围 0~127 */
    SSD1306_WriteCmd(0x21); SSD1306_WriteCmd(0); SSD1306_WriteCmd(127);

    /* 设置页地址范围 0~7 */
    SSD1306_WriteCmd(0x22); SSD1306_WriteCmd(0); SSD1306_WriteCmd(7);

    /* 批量写入1024字节位图数据 */
    SSD1306_WriteMultiData(bitmap, SSD1306_WIDTH * SSD1306_HEIGHT / 8);
}

/**
  * @brief  刷新显存缓冲区到屏幕
  * @param  buffer: 指向1024字节缓冲区的指针
  */
void SSD1306_Refresh(const uint8_t *buffer)
{
    SSD1306_DrawBitmap(buffer);
}

/**
  * @brief  在指定位置显示一个字节的垂直数据
  */
void SSD1306_DrawByte(uint8_t x, uint8_t page, uint8_t data)
{
    SSD1306_SetCursor(page, x);
    SSD1306_WriteData(data);
}

/**
  * @brief  开启OLED显示
  */
void SSD1306_DisplayOn(void)
{
    SSD1306_WriteCmd(0xAF);
}

/**
  * @brief  关闭OLED显示 (休眠模式)
  */
void SSD1306_DisplayOff(void)
{
    SSD1306_WriteCmd(0xAE);
}
