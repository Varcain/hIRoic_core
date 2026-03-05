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

#ifndef INC_LVGL_UI_CORE_H_
#define INC_LVGL_UI_CORE_H_

#include <stdint.h>

/* All functions must be called under the platform's LVGL lock */
int lvgl_ui_create_widgets(const char *title);
void lvgl_ui_update_cpu(unsigned int pct);
void lvgl_ui_update_ir(const char *name, unsigned int samples);
void lvgl_ui_update_vu(int16_t peak);

#endif /* INC_LVGL_UI_CORE_H_ */
