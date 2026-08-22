#include "finger_detection.h"

#define IR_UPPER_THRESHOLD 50000U
#define IR_LOWER_THRESHOLD 40000U

bool finger_signal_present(uint32_t ir)
{
	return ir >= IR_UPPER_THRESHOLD;
}

bool finger_signal_absent(uint32_t ir)
{
	return ir <= IR_LOWER_THRESHOLD;
}
