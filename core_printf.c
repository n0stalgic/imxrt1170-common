/*
 * core_printf.c
 *
 *  Created on: Dec 21, 2025
 *      Author: chris
 */

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "sysdef.h"
#include "mcmgr.h"
#include "core_printf.h"
#include "fsl_debug_console.h"
#include "periph_mutex.h"

s32 core_printf(const char* fmt, ...)
{
	/* Lock UART for exclusive inter-core access */
	periph_lock(PERIPH_UART);

	PRINTF("[Core %lu] ", MCMGR_GetCurrentCore());

	va_list args;
	va_start(args, fmt);
	s32 result = DbgConsole_Vprintf(fmt, args);
	va_end(args);

	/* Release UART lock */
	periph_unlock(PERIPH_UART);

	return result;
}

void print_banner(const char* label, const char* value)
{
	#define BANNER_WIDTH 50
	#define MIN_DOTS 3

	s32 label_len = strlen(label);
	s32 value_len = strlen(value);
	s32 dots = BANNER_WIDTH - label_len - value_len;

	if (dots < MIN_DOTS)
	{
		dots = MIN_DOTS;
	}

	/* Lock UART for atomic banner printing */
	periph_lock(PERIPH_UART);

	PRINTF("[Core %lu] %s", MCMGR_GetCurrentCore(), label);
	for (s32 i = 0; i < dots; i++)
	{
		PRINTF(".");
	}
	PRINTF("%s\r\n", value);

	periph_unlock(PERIPH_UART);
}

