/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : gif_player.c
  * @brief          : OLED GIF动画播放器实现
  *                   阻塞式 + 非阻塞式, 纯上层调用ssd1306驱动
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gif_player.h"
#include "ssd1306.h"

/* 非阻塞播放器内部状态 ------------------------------------------------------*/
static struct {
    GIF_State       state;          /* 当前状态 */
    const uint8_t **frame;          /* 帧指针数组 */
    uint8_t         count;          /* 总帧数 */
    uint8_t         index;          /* 当前帧序号 */
    uint16_t        delay;          /* 帧间隔(ms) */
    int16_t         loops;          /* 剩余循环次数, -1=无限 */
    int16_t         totalLoops;     /* 总循环次数(记录初始值) */
    uint32_t        lastTick;       /* 上次帧切换的时间戳 */
} g_gif;

/* ==================== 阻塞式API ==================== */

/**
  * @brief  阻塞式播放GIF动画
  */
void GIF_Play(const uint8_t *frames[], uint8_t frameCount,
              uint16_t delayMs, int16_t loops)
{
    if (frames == NULL || frameCount == 0) return;
    if (delayMs == 0) delayMs = 50;  /* 最小50ms防止刷太快 */

    int16_t remaining = loops;       /* 剩余循环次数 */

    while (remaining != 0)
    {
        for (uint8_t i = 0; i < frameCount; i++)
        {
            SSD1306_DrawBitmap(frames[i]);  /* 刷一帧 */
            HAL_Delay(delayMs);              /* 等待 */
        }

        if (remaining > 0) remaining--;     /* 固定次数递减 */
        /* remaining == -1 永远不减, 无限循环 */
    }
}

/**
  * @brief  阻塞式播放一轮 (play once)
  */
void GIF_PlayOnce(const uint8_t *frames[], uint8_t frameCount,
                  uint16_t delayMs)
{
    GIF_Play(frames, frameCount, delayMs, 0);
}

/**
  * @brief  阻塞式无限循环播放
  */
void GIF_PlayLoop(const uint8_t *frames[], uint8_t frameCount,
                  uint16_t delayMs)
{
    GIF_Play(frames, frameCount, delayMs, -1);
}

/* ==================== 非阻塞式API ==================== */

/**
  * @brief  启动非阻塞GIF播放
  */
void GIF_Start(const uint8_t *frames[], uint8_t frameCount,
               uint16_t delayMs, int16_t loops)
{
    if (frames == NULL || frameCount == 0) return;

    g_gif.frame  = frames;
    g_gif.count  = frameCount;
    g_gif.delay  = (delayMs == 0) ? 50 : delayMs;
    g_gif.loops  = loops;
    g_gif.totalLoops = loops;
    g_gif.index  = 0;
    g_gif.state  = GIF_STATE_PLAYING;
    g_gif.lastTick = HAL_GetTick();

    /* 立即显示第一帧 */
    SSD1306_DrawBitmap(g_gif.frame[0]);
}

/**
  * @brief  非阻塞调度函数, 需在主循环反复调用
  * @retval 当前播放状态
  */
GIF_State GIF_Tick(void)
{
    if (g_gif.state != GIF_STATE_PLAYING)
    {
        return g_gif.state;
    }

    /* 检查是否到了切换下一帧的时间 */
    uint32_t now = HAL_GetTick();

    if ((now - g_gif.lastTick) >= g_gif.delay)
    {
        g_gif.lastTick = now;

        /* 切换到下一帧 */
        g_gif.index++;

        if (g_gif.index >= g_gif.count)
        {
            /* 一轮播放完成 */
            g_gif.index = 0;

            if (g_gif.loops > 0)
            {
                g_gif.loops--;
                if (g_gif.loops == 0)
                {
                    g_gif.state = GIF_STATE_DONE;
                    return g_gif.state;
                }
            }
            /* loops == -1 无限, 继续循环 */
        }

        /* 刷新当前帧到屏幕 */
        SSD1306_DrawBitmap(g_gif.frame[g_gif.index]);
    }

    return g_gif.state;
}

/**
  * @brief  停止非阻塞播放
  */
void GIF_Stop(void)
{
    g_gif.state = GIF_STATE_IDLE;
    g_gif.index = 0;
}

/**
  * @brief  获取当前播放状态
  */
GIF_State GIF_GetState(void)
{
    return g_gif.state;
}

/**
  * @brief  获取当前帧序号
  */
uint8_t GIF_GetCurrentFrame(void)
{
    return g_gif.index;
}
