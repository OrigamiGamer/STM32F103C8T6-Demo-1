#ifndef OLED_H
#define OLED_H

#include <stdint.h>

void oled_send_cmds(uint8_t *cmds, uint16_t size);

void oled_send_cmd(uint8_t cmd);

void oled_init();

#endif // OLED_H