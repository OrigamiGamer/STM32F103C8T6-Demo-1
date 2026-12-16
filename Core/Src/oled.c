#include "oled.h"

#include "i2c.h"
#include "main.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_i2c.h"

#include <stdint.h>
#include <string.h>

// 0111100
#define I2C_OLED_ADDRESS (0x3C << 1)

#define OLED_MAX_PAGE 8
#define OLED_MAX_COLUMN 128
#define OLED_MAX_LINE 8

#define OLED_MAX_WIDTH OLED_MAX_COLUMN
#define OLED_MAX_HEIGHT (OLED_MAX_LINE * OLED_MAX_PAGE)

// ======== Low Layer ========

inline void OLED_Delay(uint32_t time) {
    // HAL delay
    HAL_Delay(time);
}

inline void OLED_SendData(uint8_t *data_buffer, uint32_t size) {
    HAL_I2C_Master_Transmit(&hi2c1, I2C_OLED_ADDRESS, data_buffer, size,
                            HAL_MAX_DELAY);
}

void OLED_SendCmd(uint8_t cmd) {
    uint8_t cmd_buf[2];
    cmd_buf[0] = 0x00U;
    cmd_buf[1] = cmd;
    OLED_SendData(cmd_buf, sizeof(cmd_buf));
    // HAL_I2C_Master_Transmit(&hi2c1, I2C_OLED_ADDRESS, cmd_buf,
    // sizeof(cmd_buf),
    //                         HAL_MAX_DELAY);
}

void OLED_SendCmds(uint8_t *cmds, uint32_t size) {
    uint8_t cmd_buf[size + 1];
    cmd_buf[0] = 0x00U;
    memcpy(&cmd_buf[1], cmds, size);
    OLED_SendData(cmd_buf, sizeof(cmd_buf));
    // HAL_I2C_Master_Transmit(&hi2c1, I2C_OLED_ADDRESS, cmd_buf,
    // sizeof(cmd_buf),
    //                         HAL_MAX_DELAY);
}

// ======== Middle Layer ========

void OLED_Init() {
    uint8_t ssd1306_init_cmds[] = {

        // Set Display OFF (AEh): display OFF / sleep mode.
        // 关闭显示, 进入休眠模式 (RESET 默认状态)。
        0xAE,

        // Set Memory Addressing Mode (20h), argument A[7:0] = 0x02.
        // A[1:0] = 10b: page addressing mode (RESET). The B0h/00h/10h commands
        // below require this mode.
        // 内存寻址模式: A[1:0] = 10b 选择页寻址模式 (RESET); 下面的
        // B0h/00h/10h 命令仅在该模式下有效。
        0x20,
        0x02,

        // Set Page Start Address for Page Addressing Mode (B0h-B7h).
        // X[2:0] = 000b: GDDRAM page start address = PAGE0 (page addressing
        // mode only).
        // 页寻址模式下设置 GDDRAM 页起始地址 = PAGE0 (仅页寻址模式有效)。
        0xB0,

        // Set COM Output Scan Direction (C0h/C8h).
        // C8h: remapped mode, scan from COM[N-1] to COM0, where N is the
        // multiplex ratio.
        // COM 输出扫描方向: C8h 为重映射模式, 扫描顺序为从 COM[N-1] 到
        // COM0 (上下镜像); C0h 为正常模式 (RESET)。
        0xC8,

        // Set Lower Column Start Address for Page Addressing Mode (00h-0Fh).
        // X[3:0] = 0000b: lower nibble of column start address = 0 (page
        // addressing mode only).
        // 页寻址模式下设置列起始地址低 4 位 = 0 (仅页寻址模式有效)。
        0x00,

        // Set Higher Column Start Address for Page Addressing Mode (10h-1Fh).
        // X[3:0] = 0000b: higher nibble of column start address = 0 (page
        // addressing mode only).
        // 页寻址模式下设置列起始地址高 4 位 = 0 (仅页寻址模式有效)。
        0x10,

        // Set Display Start Line (40h-7Fh).
        // X[5:0] = 000000b: display start line = 0 (range 0-63, RESET = 0).
        // 设置显示起始行 = 0 (范围 0-63, RESET = 0)。
        0x40,

        // Set Contrast Control for BANK0 (81h), followed by A[7:0] = 0xDF.
        // 设置对比度 = 0xDF (223/255); 0x00-0xFF 共 256 级, 数值越大越亮,
        // RESET = 0x7F。
        0x81,
        0xDF,

        // Set Segment Re-map (A0h/A1h).
        // A1h: column address 127 is mapped to SEG0 (horizontal mirror); A0h is
        // the RESET setting.
        // 段重映射: A1h 将列地址 127 映射到 SEG0 (左右镜像); A0h 为列 0 映射到
        // SEG0 (RESET)。
        0xA1,

        // Set Normal/Inverse Display (A6h/A7h).
        // A6h: normal display (RAM 0 = pixel OFF, RAM 1 = pixel ON); A7h:
        // inverse display.
        // 正常显示: RAM 中 0 熄灭, 1 点亮; A7h 为反色显示。
        0xA6,

        // Set Multiplex Ratio (A8h), followed by A[5:0] = 0x3F.
        // MUX ratio = A[5:0] + 1 = 64; valid range is 16-64 MUX (128x32 panel
        // uses 0x1F for 32 MUX).
        // 设置 MUX 复用率 = A[5:0] + 1 = 64 行; 有效范围 16-64 (128x32 屏用
        // 0x1F, 即 32 行)。
        0xA8,
        0x3F,

        // Entire Display ON (A4h/A5h).
        // A4h: display output follows RAM content (RESET); A5h: entire display
        // ON, ignoring RAM content.
        // 显示输出跟随 GDDRAM 内容 (RESET); A5h 为全亮显示, 忽略 RAM 内容。
        0xA4,

        // Set Display Offset (D3h), followed by A[5:0] = 0x00.
        // Vertical shift by COM = 0 (range 0-63, RESET = 0).
        // 设置 COM 垂直偏移 = 0 (范围 0-63, RESET = 0)。
        0xD3,
        0x00,

        // Set Display Clock Divide Ratio/Oscillator Frequency (D5h), followed
        // by A[7:0] = 0xF0.
        // A[3:0] = 0000b: divide ratio = 1. A[7:4] = 1111b: highest oscillator
        // frequency setting.
        // 显示时钟分频比 = A[3:0] + 1 = 1; 振荡频率档位 = 1111b (最高档,
        // RESET = 1000b, 频率随该值增大而升高)。
        0xD5,
        0xF0,

        // Set Pre-charge Period (D9h), followed by A[7:0] = 0x22.
        // A[3:0] = 2: phase 1 = 2 DCLK. A[7:4] = 2: phase 2 = 2 DCLK (RESET =
        // 0x22).
        // 预充电周期: Phase 1 = 2 DCLK, Phase 2 = 2 DCLK (RESET = 0x22)。
        0xD9,
        0x22,

        // Set COM Pins Hardware Configuration (DAh), followed by A[5:4] = 01b
        // (0x12).
        // A[4] = 1: alternative COM pin configuration (RESET). A[5] = 0:
        // disable COM left/right remap (RESET).
        // COM 引脚硬件配置: A[4] = 1 选择交替式 (alternative) COM 引脚配置;
        // A[5] = 0 禁用 COM 左右重映射 (128x32 屏用 0x02)。
        0xDA,
        0x12,

        // Set VCOMH Deselect Level (DBh), followed by A[6:4] = 010b (0x20).
        // VCOMH deselect level is approx. 0.77 * VCC (RESET); 0x00 is approx.
        // 0.65 * VCC, 0x30 is approx. 0.83 * VCC.
        // 设置 VCOMH 电平约为 0.77 * VCC (RESET); 0x00 约为 0.65 * VCC, 0x30
        // 约为 0.83 * VCC。
        0xDB,
        0x20,

        // Charge Pump Setting (8Dh), followed by A[2] = 1 (0x14).
        // Enable charge pump during display on; the internal regulator
        // generates about 7.5 V VCC for the OLED driver.
        // 开启电荷泵 (显示开启期间有效); 内部稳压器为 OLED 驱动级产生约
        // 7.5 V 的 VCC (模块必需)。
        0x8D,
        0x14,

        // Set Display ON (AFh): display ON in normal mode.
        // 打开显示, 进入正常显示模式 (AEh 为关闭显示/休眠)。
        0xAF,
    };
    OLED_Delay(100);
    OLED_SendCmds(ssd1306_init_cmds, sizeof(ssd1306_init_cmds));

    // for (uint32_t i = 0; i < 100; i++) {
    //     uint8_t lower_bits = i & 0x0F;
    //     uint8_t higher_bits = ((i & 0xF0) >> 4) | 0x10;
    //     static uint8_t cmds_set_pos[] = {
    //         // set page
    //         0xB0, // set to page 0
    //         // set column
    //         0x00, // set column lower 4 bits to 0
    //         0x10  // set column higher 4 bits to 0
    //     };
    //     cmds_set_pos[1] = lower_bits;
    //     cmds_set_pos[2] = higher_bits;
    //     OLED_SendCmds(cmds_set_pos, sizeof(cmds_set_pos));

    //     static uint8_t cmds_set_data[] = {
    //         0x40,     // header of data
    //         0x01 << 7 // data (8 bits to 8 pixels)
    //     };
    //     OLED_SendData(cmds_set_data, sizeof(cmds_set_data));
    //     // notes: writing full 8 bits of a column will jump to next column.
    // }
}

uint32_t OLED_cmd_page = 0;
uint32_t OLED_cmd_column_lower_bits = 0;
uint32_t OLED_cmd_column_higher_bits = 0;

// Set current page and column.
inline void OLED_SetPos(uint32_t page, uint32_t column) {
    OLED_cmd_page = 0xB0 | page;
    OLED_cmd_column_lower_bits = column & 0x0F;
    OLED_cmd_column_higher_bits = 0x10 | ((column & 0xF0) >> 4);
}

// Set pixels of current column. 8 bits for 8 pixels.
void OLED_SetPixels(uint8_t reg_pixels) {
    uint8_t cmds_set_pos[3] = {
        // set page
        OLED_cmd_page,
        // set column
        OLED_cmd_column_lower_bits,  // lower 4 bits of column
        OLED_cmd_column_higher_bits, // higher 4 bits of column
    };
    OLED_SendCmds(cmds_set_pos, sizeof(cmds_set_pos));

    uint8_t cmds_set_data[2] = {
        // set data
        0x40, // header of data
        0x00  // data (8 bits for 8 pixels)
    };
    cmds_set_data[1] = reg_pixels;
    OLED_SendData(cmds_set_data, sizeof(cmds_set_data));
}

void OLED_SetPixelsBuffer(uint8_t *reg_pixels_buffer, uint32_t size) {
    uint8_t cmds_set_pos[3] = {
        // set page
        OLED_cmd_page, //
        // set column
        OLED_cmd_column_lower_bits, //
        OLED_cmd_column_higher_bits //
    };
    OLED_SendCmds(cmds_set_pos, sizeof(cmds_set_pos));

    uint8_t cmds_set_data[1 + size];
    // set data
    cmds_set_data[0] = 0x40;                            // header of data
    memcpy(&cmds_set_data[1], reg_pixels_buffer, size); // data

    OLED_SendData(cmds_set_data, sizeof(cmds_set_data));
}

uint8_t OLED_GRAM[OLED_MAX_PAGE][OLED_MAX_COLUMN]; // [page][column]

void OLED_NewFrame() {
    // clear screen
    for (uint32_t page = 0; page < OLED_MAX_PAGE; page++) {
        memset(OLED_GRAM[page], 0x00, OLED_MAX_COLUMN);
    }
}

void OLED_ShowFrame() {
    for (uint32_t page = 0; page < OLED_MAX_PAGE; page++) {
        OLED_SetPos(page, 0);
        OLED_SetPixelsBuffer(OLED_GRAM[page], OLED_MAX_COLUMN);
    }
}

uint32_t OLED_frame = 0;
uint32_t OLED_timer = 0;
uint32_t OLED_fps = 0;
void OLED_TestFrame() {
    OLED_timer += delta_time;
    OLED_frame++;

    if (OLED_timer >= 1000) {
        OLED_fps = OLED_frame;

        OLED_timer = 0;
        OLED_frame = 0;
    }
    memset(OLED_GRAM[0], (0x01 << 3), OLED_fps);
    OLED_GRAM[0][59] |= (0x01 << 4) | (0x01 << 5);

    // for (uint32_t page = 0; page < OLED_MAX_PAGE; page++) {
    //     memset(OLED_GRAM[page], (0x01 << 3), OLED_MAX_COLUMN);
    // }
}

// ======== High Layer - Graphic Interface ========

inline void OLED_Graphic_DrawPixel(uint16_t x, uint16_t y) {
    uint32_t page = y / OLED_MAX_LINE;
    if (page >= 1) {
        page -= 1;
    }
    uint8_t column = x;
    OLED_GRAM[page][column] = 0x01 << (y % OLED_MAX_LINE);
}
