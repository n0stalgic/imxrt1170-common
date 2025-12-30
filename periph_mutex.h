/*
 * periph_mutex.h - Inter-core peripheral mutex using SEMA4
 *
 * Created on: Dec 22, 2025
 * Author: chris
 */

#ifndef PERIPH_MUTEX_H_
#define PERIPH_MUTEX_H_

#include "sysdef.h"

/*******************************************************************************
 * Peripheral Identifiers
 ******************************************************************************/
typedef enum {
    PERIPH_UART = 0,    /* Debug console / UART */
    PERIPH_SPI,         /* SPI bus (if needed) */
    PERIPH_I2C,         /* I2C bus (if needed) */
    PERIPH_COUNT        /* Total number of peripherals */
} periph_id_t;

/*******************************************************************************
 * API
 ******************************************************************************/

/**
 * @brief Initialize peripheral mutex system
 * Call once from each core during initialization
 */
void periph_mutex_init(void);

/**
 * @brief Lock a peripheral for exclusive access
 * Blocks until lock is acquired
 *
 * @param periph Peripheral to lock
 */
void periph_lock(periph_id_t periph);

/**
 * @brief Unlock a peripheral
 *
 * @param periph Peripheral to unlock
 */
void periph_unlock(periph_id_t periph);

/**
 * @brief Try to lock a peripheral without blocking
 *
 * @param periph Peripheral to lock
 * @return TRUE if locked successfully, FALSE if already locked
 */
u8 periph_trylock(periph_id_t periph);

#endif /* PERIPH_MUTEX_H_ */
