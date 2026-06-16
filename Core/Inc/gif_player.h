/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : gif_player.h
  * @brief          : OLED GIF动画播放器
  *                   支持阻塞/非阻塞两种播放模式
  *                   不修改ssd1306驱动，纯上层调用
  *
  * 使用方式:
  * ============================================================
  * 1. 在 image.h 中定义你的帧数组 (每帧 1024 字节)
  *    static const uint8_t gif_frame0[1024] = { ... };
  *    static const uint8_t gif_frame1[1024] = { ... };
  *    ...
  *
  * 2. 创建帧指针数组:
  *    const uint8_t *gif_frames[] = {
  *        gif_frame0, gif_frame1, gif_frame2,
  *        gif_frame3, gif_frame4, gif_frame5, gif_frame6
  *    };
  *
  * 3. 播放动画:
  *    // 阻塞方式 - 循环播放 (最简单)
  *    GIF_Play(gif_frames, 7, 100, -1);
  *
  *    // 非阻塞方式 - 在while(1)中调度
  *    GIF_Start(gif_frames, 7, 100);
  *    while(1) { GIF_Tick(); }
  * ============================================================
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __GIF_PLAYER_H__
#define __GIF_PLAYER_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* GIF播放状态 */
typedef enum {
    GIF_STATE_IDLE   = 0,   /* 空闲/未启动 */
    GIF_STATE_PLAYING,      /* 播放中 */
    GIF_STATE_DONE           /* 播放完成 (固定次数模式) */
} GIF_State;

/* GIF配置结构体 */
typedef struct {
    const uint8_t **frame;   /* 帧指针数组 */
    uint8_t         count;   /* 总帧数 */
    uint16_t        delay;   /* 帧间隔 (ms) */
    int16_t         loops;   /* 循环次数: -1=无限, 0=播放一次, N=播放N次 */
} GIF_Config;

/* ==================== 阻塞式API (简单直接) ==================== */

/**
  * @brief  阻塞式播放GIF动画
  * @param  frames:     帧指针数组 (const uint8_t *[])
  * @param  frameCount: 帧总数
  * @param  delayMs:    每帧间隔时间 (毫秒)
  * @param  loops:      循环次数, -1 = 无限循环
  * @note   该函数会阻塞, 使用 HAL_Delay 控制帧率
  *
  *         例: GIF_Play(gif_frames, 7, 100, -1); // 7帧, 100ms间隔, 无限循环
  */
void GIF_Play(const uint8_t *frames[], uint8_t frameCount,
              uint16_t delayMs, int16_t loops);

/**
  * @brief  阻塞式播放GIF一轮 (play once, 等价于 loops=0)
  */
void GIF_PlayOnce(const uint8_t *frames[], uint8_t frameCount,
                  uint16_t delayMs);

/**
  * @brief  阻塞式无限循环播放 (等价于 loops=-1)
  */
void GIF_PlayLoop(const uint8_t *frames[], uint8_t frameCount,
                  uint16_t delayMs);

/* ==================== 非阻塞式API (while循环中调度) ==================== */

/**
  * @brief  启动非阻塞GIF播放
  * @param  frames:     帧指针数组
  * @param  frameCount: 帧总数
  * @param  delayMs:    每帧间隔时间 (毫秒)
  * @param  loops:      循环次数, -1 = 无限循环
  */
void GIF_Start(const uint8_t *frames[], uint8_t frameCount,
               uint16_t delayMs, int16_t loops);

/**
  * @brief  非阻塞播放调度函数, 需在主循环中反复调用
  * @retval GIF_STATE_IDLE    未启动
  * @retval GIF_STATE_PLAYING 播放中 (已刷新到下一帧)
  * @retval GIF_STATE_DONE    本轮播放结束
  *
  * @note   使用 SysTick 计时, 不阻塞CPU, 可在主循环中同时处理其他任务
  *
  *         例:
  *         GIF_Start(gif_frames, 7, 100, -1);
  *         while (1) {
  *             GIF_Tick();        // 非阻塞刷新动画帧
  *             // ... 处理其他任务 ...
  *         }
  */
GIF_State GIF_Tick(void);

/**
  * @brief  停止非阻塞播放
  */
void GIF_Stop(void);

/**
  * @brief  获取当前播放状态
  */
GIF_State GIF_GetState(void);

/**
  * @brief  获取当前帧序号 (0 ~ count-1)
  */
uint8_t GIF_GetCurrentFrame(void);

#ifdef __cplusplus
}
#endif

#endif /* __GIF_PLAYER_H__ */
