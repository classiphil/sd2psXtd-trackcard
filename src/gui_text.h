#pragma once

#include "lvgl.h"

/* Text screen for MMCEMAN_SET_TEXT: two centred lines in the same
 * size, as large as fits. Lines are separated by '\n'. */
void gui_text_create(lv_obj_t *scr);
void gui_text_set(const char *text);
