#ifndef FINGER_DETECTION_H
#define FINGER_DETECTION_H

#include <stdbool.h>
#include <stdint.h>

bool finger_signal_present(uint32_t ir);
bool finger_signal_absent(uint32_t ir);

#endif
