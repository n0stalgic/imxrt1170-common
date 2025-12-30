/*
 * core_printf.h
 *
 *  Created on: Dec 21, 2025
 *      Author: chris
 */

#ifndef CORE_PRINTF_H_
#define CORE_PRINTF_H_

#include "sysdef.h"

s32 core_printf(const char* fmt, ...);
void print_banner(const char* label, const char* value);

#define CPRINTF(...) core_printf(__VA_ARGS__)

#endif /* CORE_PRINTF_H_ */
