#include "gui_text.h"

#include <string.h>

/* Two centred lines in the same size. The largest font that fits both lines is
 * used. All digits get the same width so that a running clock does not wobble. */

#define TEXT_W 128
#define TEXT_H 64
#define LINE_LEN 32

static const lv_font_t *const fonts[] = {
    &lv_font_montserrat_28, &lv_font_montserrat_26, &lv_font_montserrat_24, &lv_font_montserrat_22,
    &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14,
};
#define FONT_COUNT (sizeof(fonts) / sizeof(fonts[0]))

static lv_obj_t *area;
static char lines[2][LINE_LEN];

static lv_coord_t digit_width(const lv_font_t *f) {
    lv_coord_t max = 0;
    for (char c = '0'; c <= '9'; c++) {
        lv_coord_t w = (lv_coord_t)lv_font_get_glyph_width(f, (uint32_t)c, 0);
        if (w > max) max = w;
    }
    return max;
}

static lv_coord_t cell_width(const lv_font_t *f, char c, lv_coord_t digit) {
    if (c >= '0' && c <= '9')
        return digit;
    return (lv_coord_t)lv_font_get_glyph_width(f, (uint32_t)(uint8_t)c, 0);
}

static lv_coord_t line_width(const lv_font_t *f, const char *s, lv_coord_t digit) {
    lv_coord_t w = 0;
    while (*s) w = (lv_coord_t)(w + cell_width(f, *s++, digit));
    return w;
}

static void draw_cb(lv_event_t *e) {
    lv_draw_ctx_t *ctx = lv_event_get_draw_ctx(e);
    lv_draw_label_dsc_t dsc;
    const lv_font_t *f = fonts[FONT_COUNT - 1];
    lv_coord_t digit = 0;

    for (size_t i = 0; i < FONT_COUNT; i++) {
        f = fonts[i];
        digit = digit_width(f);
        if (line_width(f, lines[0], digit) <= TEXT_W && line_width(f, lines[1], digit) <= TEXT_W)
            break;
    }

    lv_draw_label_dsc_init(&dsc);
    dsc.font = f;
    dsc.color = lv_color_white();
    dsc.opa = LV_OPA_COVER;

    for (int l = 0; l < 2; l++) {
        lv_coord_t x = (lv_coord_t)((TEXT_W - line_width(f, lines[l], digit)) / 2);
        lv_coord_t y = (lv_coord_t)(l * TEXT_H / 2 + (TEXT_H / 2 - f->line_height) / 2);
        if (x < 0) x = 0;
        for (const char *s = lines[l]; *s; s++) {
            uint32_t c = (uint8_t)*s;
            lv_coord_t cell = cell_width(f, *s, digit);
            lv_point_t p = {(lv_coord_t)(x + (cell - (lv_coord_t)lv_font_get_glyph_width(f, c, 0)) / 2), y};
            lv_draw_letter(ctx, &dsc, &p, c);
            x = (lv_coord_t)(x + cell);
        }
    }
}

void gui_text_create(lv_obj_t *scr) {
    area = lv_obj_create(scr);
    lv_obj_remove_style_all(area);
    lv_obj_set_pos(area, 0, 0);
    lv_obj_set_size(area, TEXT_W, TEXT_H);
    lv_obj_clear_flag(area, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_add_event_cb(area, draw_cb, LV_EVENT_DRAW_MAIN, NULL);
}

static void copy_line(char *dst, const char *src, size_t n) {
    if (n >= LINE_LEN) n = LINE_LEN - 1;
    memcpy(dst, src, n);
    dst[n] = 0;
}

void gui_text_set(const char *text) {
    const char *nl = strchr(text, '\n');
    copy_line(lines[0], text, nl ? (size_t)(nl - text) : strlen(text));
    copy_line(lines[1], nl ? nl + 1 : "", nl ? strlen(nl + 1) : 0);
    lv_obj_invalidate(area);
}
