============================================================
  STM32F103 + SSD1306 OLED (I2C) 图片/GIF显示项目
============================================================



硬件连接
--------
  PB6  -> I2C1_SCL
  PB7  -> I2C1_SDA
  OLED地址: 0x3C (修改在 Core/Inc/ssd1306.h 第22行)

修改图片内容的入口
--------------------
  Core/Inc/image.h

  这个文件里有两类数据:

  1. 静态单图: gImage_128x64[1024] 数组
  2. GIF动图:  gif_frame0 ~ gif_frame6 共7帧数组

如何生成图片数据 (取模)
------------------------
  工具: PCtoLCD2002 / Image2Lcd / 在线 image2cpp
  不过我这里用的是在线的 波特律动 网站比较方便哦
  模式: 阴码 + 列行式 (逐列式) + 低位在前
  尺寸: 128 x 64

  生成后的字节数组, 替换 image.h 中对应数组的 { } 内容即可。

  注意: 取模前确保你的模式是 "阴码" + "列行式"!
  如果显示出来是反色的, 检查这两个设置。

修改GIF帧数
-----------
  Core/Inc/image.h 开头
    #define GIF_FRAME_COUNT  7    <-- 改成你的帧数

  image.h 末尾
    static const uint8_t *gif_frames[...] = {   <-- 增减帧指针

修改动画播放速度
----------------
  Core/Src/main.c 第102行
    GIF_Start(gif_frames, GIF_FRAME_COUNT, 100, -1);
                                          ^^^
                                    帧间隔(毫秒), 越小越快

修改动画循环次数
----------------
  Core/Src/main.c 第102行 最后一个参数:
    -1  = 无限循环
     0  = 只播放一轮
     N  = 播放N轮

播放模式切换
------------
  Core/Src/main.c

  非阻塞 (默认, 可同时处理其他任务):
    GIF_Start(gif_frames, GIF_FRAME_COUNT, 100, -1);
    while(1) { GIF_Tick(); ... }

  阻塞 (简单, 独占CPU):
    GIF_PlayLoop(gif_frames, GIF_FRAME_COUNT, 100);

目录结构
--------
  Core/Inc/ssd1306.h    OLED驱动头文件 (不要改)
  Core/Src/ssd1306.c    OLED驱动实现   (不要改)
  Core/Inc/gif_player.h GIF播放器头文件
  Core/Src/gif_player.c GIF播放器实现
  Core/Inc/image.h      *** 图片数据放这里 ***
  Core/Src/main.c       主程序

编译说明
--------
  Keil MDK-ARM 打开 MDK-ARM/yx.uvprojx 即可编译下载
  STM32CubeMX 重新生成代码后, 需要手动把以下文件加回工程:
    - Core/Src/ssd1306.c
    - Core/Src/gif_player.c
