#pragma once

#include <stdbool.h>
#include <stdint.h>

void oled_update_last_action_time(void);
int oled_init(void);
void oled_clear(void);
void oled_draw_pixel(int x, int y);
void oled_show(void);
/* Shows a complete picture: rows of 8 pixels height, bit 0 on top */
void oled_show_frame(const uint8_t *frame);
void oled_set_contrast(uint8_t v);
void oled_set_vcomh(uint8_t v);
void oled_draw_text(const char *s);
bool oled_is_powered_on(void);
void oled_flip(bool flip);
void oled_task(void);
