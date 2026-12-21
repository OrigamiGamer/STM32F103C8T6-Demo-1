#ifndef OLED_H
#define OLED_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    // ======== Low Layer ========

    void OLED_Delay(uint32_t time);

    void OLED_SendData(uint8_t data);
    void OLED_SendDataBuffer(uint8_t* data_buffer, uint32_t size);

    void OLED_SendCmd(uint8_t cmd);
    void OLED_SendCmds(uint8_t* cmds, uint32_t size);

    // ======== Middle Layer ========

    typedef enum
    {
        OLED_COLOR_MODE_NORMAL = 0,
        OLED_COLOR_MODE_INVERSE
    } OLED_ColorMode;

    void OLED_SetColorMode(OLED_ColorMode mode);

    void OLED_SetDisplay_ON();
    void OLED_SetDisplay_OFF();

    void OLED_Init();

    void OLED_SetPosition(uint32_t page, uint32_t column);

    void OLED_SetPixels(uint8_t reg_pixels);
    void OLED_SetPixelsBuffer(uint8_t* reg_pixels_buffer, uint32_t size);

    void OLED_NewFrame();

    void OLED_ShowFrame();

    // ======== High Layer - Graphic Interface ========

    void OLED_Graphic_DrawPixel(uint16_t x, uint16_t y);

    // ======== Debug ========

    void OLED_TestFrame();

#ifdef _cplusplus
}
#endif

#endif // OLED_H