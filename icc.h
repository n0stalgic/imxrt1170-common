/*
 * icc.h
 *
 *  Created on: Dec 23, 2025
 *      Author: root
 */

#ifndef ICC_H_
#define ICC_H_

#include "sysdef.h"
#include "rpmsg_lite.h"
#include "core_msgs.h"

/**
 * @brief structure of rpmsg attributes needed to send/recv data
 */
typedef struct rpmsg_attrs
{
	volatile rpmsg_ns_handle ns_handle;
	struct   rpmsg_lite_instance *volatile rpmsg_inst;

	struct   rpmsg_lite_endpoint *volatile rpmsg_ept;
	volatile rpmsg_queue_handle rpmsg_queue;
} rpmsg_core1_attrs_t;

/**
 * @brief Message structure for TX queue (tasks -> RPMsg handler)
 * Used to request RPMsg handler to send a message to Core0
 * Message data is embedded to avoid stack variable lifetime issues
 */
typedef struct
{
	core_message_t msg;   /* Message to send (embedded, not a pointer) */
	u32 timeout_ms;       /* Send timeout in milliseconds (0 = RL_BLOCK, else RL_DONT_BLOCK) */
} icc_tx_req_t;

 /* @brief Synchronously send a message to CPU core0
 * @param attrs rpmsg attributes consist of :
 * 		  - RPMsg instance
 * 		  - nameservice handle
 * 		  - RPMsg endpoint
 * 		  - RPMsg queue
 * @param msg message to send
 * @param msg_size size of message in bytes
 * @return rc result of operation, RL_SUCCESS on successful send
 */
static inline s32  icc_sync_send(rpmsg_core1_attrs_t* attrs, void* msg, size_t msg_size)
{
	s32 rc = RL_SUCCESS;

#if defined( __MULTICORE_MASTER )
	rc = rpmsg_lite_send(attrs->rpmsg_inst, attrs->rpmsg_ept, CORE1_EPT_ADDR,
            (char *)msg, msg_size, RL_BLOCK);
#elif defined( __MULTICORE_M4SLAVE )
	rc = rpmsg_lite_send(attrs->rpmsg_inst, attrs->rpmsg_ept, CORE0_EPT_ADDR,
            (char *)msg, msg_size, RL_BLOCK);
#endif
	return rc;
}

/**
 * @brief Asynchronously send a message to CPU core0
 * @param attrs rpmsg attributes consist of :
 * 		  - RPMsg instance
 * 		  - nameservice handle
 * 		  - RPMsg endpoint
 * 		  - RPMsg queue
 * @param msg message to send
 * @param msg_size size of message in bytes
 * @return rc result of operation, RL_SUCCESS on successful send
 */
static inline s32  icc_async_send(rpmsg_core1_attrs_t* attrs, void* msg, size_t msg_size)
{
	s32 rc;

#if defined( __MULTICORE_MASTER )
	rc = rpmsg_lite_send(attrs->rpmsg_inst, attrs->rpmsg_ept, CORE1_EPT_ADDR,
            (char *)msg, msg_size, RL_DONT_BLOCK);
#elif defined( __MULTICORE_M4SLAVE )
	rc = rpmsg_lite_send(attrs->rpmsg_inst, attrs->rpmsg_ept, CORE0_EPT_ADDR,
            (char *)msg, msg_size, RL_DONT_BLOCK);
#endif
	return rc;
}

/**
 * @brief Synchronously recv a message from CPU core0
 * @param attrs rpmsg attributes consist of :
 * 		  - RPMsg instance
 * 		  - nameservice handle
 * 		  - RPMsg endpoint
 * 		  - RPMsg queue
 * @param msg where to place the received message
 * @param msg_size size of message in bytes of recv'd message
 * @return rc result of operation, RL_SUCCESS on successful reception
 */
static inline s32  icc_sync_recv(rpmsg_core1_attrs_t* attrs, void* msg, u32* msg_len, size_t msg_size)
{
	s32 rc;
	u32 src;

	rc = rpmsg_queue_recv(attrs->rpmsg_inst, attrs->rpmsg_queue, (u32 *)&src,
	                      (char *)msg, msg_size, msg_len, RL_BLOCK);

	return rc;
}

/**
 * @brief Asynchronously recv a message
 * @param attrs rpmsg attributes consist of :
 * 		  - RPMsg instance
 * 		  - nameservice handle
 * 		  - RPMsg endpoint
 * 		  - RPMsg queue
 * @param msg where to place the received message
 * @param msg_size size of message in bytes of recv'd message
 * @return rc result of operation, RL_SUCCESS on successful reception
 */
static inline s32  icc_async_recv(rpmsg_core1_attrs_t* attrs, void* msg, u32* msg_len, size_t msg_size)
{
	s32 rc;
	u32 src;

	rc = rpmsg_queue_recv(attrs->rpmsg_inst, attrs->rpmsg_queue, (u32 *)&src,
	                      (char *)msg, msg_size, msg_len, RL_DONT_BLOCK);

	return rc;
}

/**
 * @brief Drain queue by replacing existing queue with a new one
 */
static inline _Bool icc_drain_rx_queue(rpmsg_core1_attrs_t* attrs)
{
	s32 rc = rpmsg_queue_destroy(attrs->rpmsg_inst, attrs->rpmsg_queue);
	if (rc != RL_SUCCESS)
	{
		return 0;
	}

	attrs->rpmsg_queue = rpmsg_queue_create(attrs->rpmsg_inst);
	if (attrs->rpmsg_queue == NULL)
	{
		return 0;
	}

	return 1;



}

#endif /* ICC_H_ */
