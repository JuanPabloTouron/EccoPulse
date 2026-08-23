#ifndef PPG_TYPES_H
#define PPG_TYPES_H

#include <stdint.h>

typedef enum {
	APP_STATE_INVALID,
    APP_STATE_INITIALIZING,
    APP_STATE_WAITING,
    APP_STATE_MEASURING,
    APP_STATE_ERROR
} app_state_e;

typedef enum{
	APP_INITIALIZING_ERROR,
	APP_I2C_ERROR,
	BUFFER_INITIALIZATION_ERROR
} app_error_e;


typedef struct
{
    uint32_t timestamp_us;
    uint32_t red;
    uint32_t ir;
} sample_frame_s;

#endif
