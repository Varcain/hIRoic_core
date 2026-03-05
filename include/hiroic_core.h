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

#ifndef HIROIC_CORE_H
#define HIROIC_CORE_H

/* Logging */
#if defined(__ZEPHYR__)
  #include <zephyr/sys/printk.h>
  #define HIROIC_LOG(...) printk(__VA_ARGS__)
#else
  #include <stdio.h>
  #define HIROIC_LOG(...) printf(__VA_ARGS__)
#endif

/* Alignment */
#define HIROIC_ALIGNED(n) __attribute__((aligned(n)))

#endif /* HIROIC_CORE_H */
