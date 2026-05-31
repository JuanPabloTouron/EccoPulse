#ifndef MAX30102_H
#define MAX30102_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define MAX30102_ADDR (0x57 << 1)

bool max30102_init(void);

bool max30102_read_sample(uint32_t *red, uint32_t *ir);

#endif
