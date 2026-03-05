/*
 * Copyright (C) 2026 Kamil Lulko <kamil.lulko@gmail.com>
 *
 * This file is part of hIRoic.
 *
 * hIRoic is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * hIRoic is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with hIRoic. If not, see <https://www.gnu.org/licenses/>.
 */

#include "lvgl_ui_core.h"
#include "hiroic_core.h"
#include <stdbool.h>
#include <stdio.h>
#if defined(__ZEPHYR__)
#include <lvgl.h>
#else
#include <lvgl/lvgl.h>
#endif

static lv_obj_t *cpu_label;
static lv_obj_t *ir_label;
static lv_obj_t *vu_bar;
static bool initialized = false;

int lvgl_ui_create_widgets(const char *title)
{
	/* Black background */

	lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);

	/* Title */

	lv_obj_t *title_label = lv_label_create(lv_screen_active());
	lv_label_set_text(title_label, title);
	lv_obj_set_pos(title_label, 10, 10);
	lv_obj_set_style_text_color(title_label, lv_color_white(), 0);
	lv_obj_set_style_text_font(title_label, &lv_font_montserrat_32, 0);

	/* CPU label */

	cpu_label = lv_label_create(lv_screen_active());
	lv_label_set_text(cpu_label, "CPU: 0%");
	lv_obj_set_pos(cpu_label, 10, 55);
	lv_obj_set_style_text_color(cpu_label, lv_color_make(0, 255, 0), 0);
	lv_obj_set_style_text_font(cpu_label, &lv_font_montserrat_14, 0);

	/* IR info label */

	ir_label = lv_label_create(lv_screen_active());
	lv_label_set_text(ir_label, "IR: default (460 samples)");
	lv_obj_set_pos(ir_label, 10, 80);
	lv_obj_set_style_text_color(ir_label, lv_color_white(), 0);
	lv_obj_set_style_text_font(ir_label, &lv_font_montserrat_14, 0);

	/* VU meter bar */

	vu_bar = lv_bar_create(lv_screen_active());
	lv_obj_set_size(vu_bar, 200, 12);
	lv_obj_set_pos(vu_bar, 10, 105);
	lv_bar_set_range(vu_bar, 0, 100);
	lv_bar_set_value(vu_bar, 0, LV_ANIM_OFF);
	lv_obj_set_style_bg_color(vu_bar, lv_color_make(40, 40, 40),
	                          LV_PART_MAIN);
	lv_obj_set_style_bg_color(vu_bar, lv_color_make(0, 200, 0),
	                          LV_PART_INDICATOR);

	initialized = true;
	HIROIC_LOG("LVGL widgets created\n");
	return 0;
}

void lvgl_ui_update_cpu(unsigned int pct)
{
	char buf[32];

	if (!initialized || cpu_label == NULL) {
		return;
	}

	snprintf(buf, sizeof(buf), "CPU: %u%%", pct);
	lv_label_set_text(cpu_label, buf);
}

void lvgl_ui_update_ir(const char *name, unsigned int samples)
{
	char buf[80];

	if (!initialized || ir_label == NULL) {
		return;
	}

	snprintf(buf, sizeof(buf), "IR: %s (%u samples)", name, samples);
	lv_label_set_text(ir_label, buf);
}

void lvgl_ui_update_vu(int16_t peak)
{
	uint32_t level;

	if (!initialized || vu_bar == NULL) {
		return;
	}

	level = ((uint32_t)(peak > 0 ? peak : 0) * 100U) / 32767U;
	lv_bar_set_value(vu_bar, level, LV_ANIM_OFF);
}
