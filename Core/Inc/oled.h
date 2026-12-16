#ifndef OLED_H
#define OLED_H

#include <stdint.h>

// ======== Low Layer ========

void OLED_Delay(uint32_t time);

void OLED_SendData(uint8_t *data_buffer, uint32_t size);

void OLED_SendCmd(uint8_t cmd);

void OLED_SendCmds(uint8_t *cmds, uint32_t size);

// ======== Middle Layer ========

void OLED_Init();

void OLED_SetPos(uint32_t page, uint32_t column);

void OLED_SetPixels(uint8_t reg_pixels);

void OLED_SetPixelsBuffer(uint8_t *reg_pixels_buffer, uint32_t size);

void OLED_NewFrame();

void OLED_ShowFrame();

void OLED_TestFrame();

// ======== High Layer - Graphic Interface ========

void OLED_Graphic_DrawPixel(uint16_t x, uint16_t y);

#endif // OLED_H