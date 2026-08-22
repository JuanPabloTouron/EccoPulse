#ifndef MAX30102_H
#define MAX30102_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define MAX30102_ADDR (0x57 << 1)

typedef enum {
    MAX30102_STATUS_OK,
	MAX30102_STATUS_NO_DATA,
	MAX30102_STATUS_I2C_ERROR,
	MAX30102_STATUS_INVALID_ARGUMENT
} max30102_status_e;

max30102_status_e max30102_init(void);

max30102_status_e max30102_read_sample(uint32_t *red, uint32_t *ir);

#endif
