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

#ifndef INC_IR_CONVERT_H_
#define INC_IR_CONVERT_H_

#include "wav_parser.h"

int is_wav_file(const char *filename);
int ir_convert_samples(WAV_Data *wavData, int *ir,
                       unsigned int *length, unsigned int *fs);

#endif /* INC_IR_CONVERT_H_ */
