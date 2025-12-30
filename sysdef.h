/*
 * sysdef.h
 *
 *  Created on: Dec 20, 2025
 *      Author: chris
 */

#ifndef SYSDEF_H_
#define SYSDEF_H_

#include <stdint.h>
#include <stddef.h>


#define FALSE 0
#define TRUE  1

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef enum
{
	LED_FREQ_6HZ = 167,
	LED_FREQ_2HZ = 500,
	LED_FREQ_DEF = 500
} led_freq_t;


/*******************************************************************************
 * SEMA4 Definitions for Inter-Core Synchronization
 ******************************************************************************/
/* SEMA4 gate assignments */
#define SEMA4_GATE_UART  0

/*******************************************************************************
 * RTOS Definitions for Memory Synchronization
 ******************************************************************************/

// enter a critical section. in order to ensure mutual exclusion, m must be a mutex
#ifdef SDK_OS_FREE_RTOS
#define ENTER_CRITICAL_SECTION(m) 	xSemaphoreTake(m, portMAX_DELAY)
#define EXIT_CRITICAL_SECTION(m) 	xSemaphoreGive(m)
#endif

/*******************************************************************************
 * Error Checking Macros
 ******************************************************************************/

/* Check FreeRTOS return codes (pdPASS/pdFAIL) */
#define CHECK_RTOS(x) \
    do { \
        if ((x) != pdPASS) { \
            CPRINTF("ERROR: %s failed at %s:%d\r\n", #x, __FILE__, __LINE__); \
            return pdFAIL; \
        } \
    } while(0)

/* Check for NULL pointers */
#define CHECK_NULL(ptr) \
    do { \
        if ((ptr) == nullptr) { \
            CPRINTF("ERROR: NULL pointer '%s' at %s:%d\r\n", #ptr, __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

/* Check condition (generic) */
#define CHECK_COND(cond) \
    do { \
        if (!(cond)) { \
            CPRINTF("ERROR: Condition '%s' failed at %s:%d\r\n", #cond, __FILE__, __LINE__); \
            return pdFAIL; \
        } \
    } while(0)

/* Assert with message (uses configASSERT behavior) */
#define ASSERT_MSG(cond, msg) \
    do { \
        if (!(cond)) { \
            CPRINTF("ASSERT: %s at %s:%d\r\n", msg, __FILE__, __LINE__); \
            configASSERT(0); \
        } \
    } while(0)

/* Goto label on error */
#define GOTO_IF_NULL(x, label, err) \
    do { \
        if ((x) == NULL) { \
        	err = TRUE; \
            CPRINTF("ERROR: %s failed at %s:%d\r\n", #x, __FILE__, __LINE__); \
            goto label; \
        } \
		else \
		{ \
			err = FALSE; \
		} \
    } while(0)

#endif /* SYSDEF_H_ */
