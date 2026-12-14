#ifndef OLED_H
#define OLED_H

#include <stdint.h>

void OLED_SendCmd(uint8_t cmd);

void OLED_SendCmds(uint8_t *cmds, uint32_t size);

void OLED_Init();

#endif // OLED_H