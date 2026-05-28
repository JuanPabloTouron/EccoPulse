#ifndef PPG_TYPES_H
#define PPG_TYPES_H

#include <stdint.h>

typedef struct
{
    uint32_t timestamp_us;
    uint32_t red;
    uint32_t ir;
} ppg_sample_t;

#endif
