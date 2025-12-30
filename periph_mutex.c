/*
 * periph_mutex.c - Inter-core peripheral mutex implementation
 *
 * Created on: Dec 22, 2025
 * Author: chris
 */

#include "periph_mutex.h"
#include "fsl_sema4.h"
#include "fsl_common.h"
#include "mcmgr.h"
#include "FreeRTOS.h"
#include "semphr.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Map peripheral IDs to SEMA4 gate numbers */
static const u8 periph_to_gate[] = {
    [PERIPH_UART] = 0,
    [PERIPH_SPI]  = 1,
    [PERIPH_I2C]  = 2,
};

/* FreeRTOS mutexes for intra-core synchronization */
static SemaphoreHandle_t periph_rtos_mutex[PERIPH_COUNT] = {NULL};

/*******************************************************************************
 * Private Functions
 ******************************************************************************/

/*******************************************************************************
 * Public Functions
 ******************************************************************************/

void periph_mutex_init(void)
{
    static u8 initialized = FALSE;

    if (!initialized)
    {
        /* Initialize SEMA4 peripheral for inter-core sync */
        SEMA4_Init(SEMA4);
        SEMA4_ResetAllGates(SEMA4);

        /* Note: FreeRTOS mutexes created lazily in periph_lock()
         * when FreeRTOS scheduler is running */

        initialized = TRUE;
    }
}

void periph_lock(periph_id_t periph)
{
    if (periph >= PERIPH_COUNT)
    {
        return; /* Invalid peripheral ID */
    }

    /* Lazy initialization of FreeRTOS mutex (only created when first used) */
    if (periph_rtos_mutex[periph] == NULL && xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        periph_rtos_mutex[periph] = xSemaphoreCreateMutex();
    }

    /* First: Lock FreeRTOS mutex (intra-core synchronization) */
    if (periph_rtos_mutex[periph] != NULL)
    {
        xSemaphoreTake(periph_rtos_mutex[periph], portMAX_DELAY);
    }

    /* Second: Lock SEMA4 gate (inter-core synchronization) */
    u8 proc_num = (u8) MCMGR_GetCurrentCore();
    u8 gate = periph_to_gate[periph];
    (void)SEMA4_Lock(SEMA4, gate, proc_num);
}

void periph_unlock(periph_id_t periph)
{
    if (periph >= PERIPH_COUNT)
    {
        return; /* Invalid peripheral ID */
    }

    /* First: Unlock SEMA4 gate (inter-core synchronization) */
    u8 gate = periph_to_gate[periph];
    SEMA4_Unlock(SEMA4, gate);

    /* Second: Unlock FreeRTOS mutex (intra-core synchronization) */
    if (periph_rtos_mutex[periph] != NULL)
    {
        xSemaphoreGive(periph_rtos_mutex[periph]);
    }
}

u8 periph_trylock(periph_id_t periph)
{
    if (periph >= PERIPH_COUNT)
    {
        return FALSE; /* Invalid peripheral ID */
    }

    u8 proc_num = MCMGR_GetCurrentCore();
    u8 gate = periph_to_gate[periph];
    status_t status;

    /* Try to lock without blocking */
    status = SEMA4_TryLock(SEMA4, gate, proc_num);

    return (status == kStatus_Success) ? TRUE : FALSE;
}
