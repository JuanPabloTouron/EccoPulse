#ifndef PPG_PROCESSING_H
#define PPG_PROCESSING_H

#include <stdbool.h>
#include <stdint.h>
#include "ppg_types.h"
#include "buffer.h"

bool ppg_buffers_init(void);
void ppg_process_sample(const sample_frame_s *input,sample_frame_s *output);
bool ppg_raw_push(const sample_frame_s *sample);
bool ppg_processed_push(const sample_frame_s *sample);
bool ppg_raw_pop(sample_frame_s *sample);
bool ppg_processed_pop(sample_frame_s *sample);
bool finger_signal_present(uint32_t ir);
bool finger_signal_absent(uint32_t ir);

#endif
