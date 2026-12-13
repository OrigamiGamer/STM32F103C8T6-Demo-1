#include "oled.h"

#include "i2c.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_i2c.h"

#include <stdint.h>

// 0111100
#define OLED_ADDRESS (0x3C << 1)
// #define OLED_ADDRESS 0x78

void oled_send_cmds(uint8_t *cmds, uint16_t size) {
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, 0x00U, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, cmds, size, HAL_MAX_DELAY);
}

void oled_send_cmd(uint8_t cmd) {
    uint8_t cmd_buf[2];
    cmd_buf[0] = 0x00U;
    cmd_buf[1] = cmd;
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, cmd_buf, 2, HAL_MAX_DELAY);
}

void oled_init() {
    static uint8_t ssd1306_init_cmds[] = {
        0xAE, /*关闭显示 display off*/

        0x20, 0x10,

        0xB0,

        0xC8,

        0x00, 0x10,

        0x40,

        0x81,

        0xDF, 0xA1,

        0xA6, 0xA8,

        0x3F,

        0xA4,

        0xD3, 0x00,

        0xD5, 0xF0,

        0xD9, 0x22,

        0xDA, 0x12,

        0xDB, 0x20,

        0x8D, 0x14,

        0xAF, /*开启显示 display ON*/
    };
    HAL_Delay(100);
    oled_send_cmds(ssd1306_init_cmds, sizeof(ssd1306_init_cmds));
}