#ifndef _CORE_MSGS_H_
#define _CORE_MSGS_H_

#include "sysdef.h"

/* ========================================================================
 * Message Types
 * ======================================================================== */

typedef enum {
    // Test messages
    MSG_TEST_PING = 0,
    MSG_TEST_PONG,
	MSG_BEGIN_CAPTURE,

    // Image data flow (CM7 → CM4)
    MSG_IMAGE_READY = 10,      // CM7: Image captured and processed

    // Buffer management (CM4 → CM7)
    MSG_BUFFER_FREE = 20,      // CM4: Buffer uploaded, now free
    MSG_HEARTBEAT   = 21,      // CM4: Periodic heartbeat (alive signal)

    // Power management (CM4 → CM7)
    MSG_POWER_MODE = 30,       // CM4: Change power mode

    // Network status (CM4 → CM7)
    MSG_NETWORK_STATUS = 40,   // CM4: Network connected/disconnected

    // Statistics/diagnostics
    MSG_STATS_REQUEST = 50,    // Request statistics
    MSG_STATS_RESPONSE = 51,   // Statistics data
} msg_type_t;

/* ========================================================================
 * Power Management
 * ======================================================================== */

typedef enum {
    POWER_FULL = 0,        // Battery > 80%, all features enabled
    POWER_REDUCED,         // Battery 40-80%, reduce frame rate
    POWER_CRITICAL,        // Battery 20-40%, minimal operation
    POWER_EMERGENCY        // Battery < 20%, survival mode
} pwr_mode_t;

/* ========================================================================
 * Image Metadata
 * ======================================================================== */

typedef struct {
    u32 buffer_id;        // Which buffer (0-7)
    u32 frame_number;     // Sequential frame number
    u32 timestamp_ms;     // Capture time (system ticks)
    u32 size_bytes;       // Image size
    u8 priority;          // 0=low, 1=normal, 2=high, 3=critical
    u8 has_motion;           // Motion detected
    u8 has_license_plate;    // License plate detected
    u8 reserved[1];       // Padding for alignment
} image_metadata_t;

/* ========================================================================
 * Statistics
 * ======================================================================== */

typedef struct {
    u32 frames_captured;
    u32 frames_processed;
    u32 frames_dropped;
    u32 buffer_pool_free;
    u32 buffer_pool_used;
} core0_stats_t;

typedef struct {
    u32 images_uploaded;
    u32 upload_failures;
    u32 images_queued;
    u8 network_connected;
    u32 storage_free_kb;
} core1_stats_t;

typedef struct test_msg
{
    u32 DATA;
} TestMsg_t;

/* ========================================================================
 * Core Message Structure
 * ======================================================================== */

/**
 * @brief Generic message structure for inter-core communication
 *
 * All messages use this structure. The 'type' field determines
 * which union member is valid.
 */
typedef struct {
    msg_type_t type;

    union {
        // Test messages
        struct {
            u32 counter;
            u32 timestamp;
        } test_ping;

        // Image data
        image_metadata_t image;

        // Buffer management
        u32 buffer_id;

        // Power management
        pwr_mode_t power_mode;

        // Network status
        u8 network_connected;

        // Statistics
        core0_stats_t cm7_stats;
        core1_stats_t cm4_stats;
    } payload;
} core_message_t;

/* ========================================================================
 * Helper Functions (optional, but useful)
 * ======================================================================== */

/**
 * @brief Get human-readable message type name
 */
static inline const char* msg_type_to_string(msg_type_t type) {
    switch(type) {
        case MSG_TEST_PING:      return "TEST_PING";
        case MSG_TEST_PONG:      return "TEST_PONG";
        case MSG_IMAGE_READY:    return "IMAGE_READY";
        case MSG_BUFFER_FREE:    return "BUFFER_FREE";
        case MSG_HEARTBEAT:      return "HEARTBEAT";
        case MSG_POWER_MODE:     return "POWER_MODE";
        case MSG_NETWORK_STATUS: return "NETWORK_STATUS";
        case MSG_STATS_REQUEST:  return "STATS_REQUEST";
        case MSG_STATS_RESPONSE: return "STATS_RESPONSE";
        default:                 return "UNKNOWN";
    }
}

#endif /* _CORE_MSGS_H_ */
