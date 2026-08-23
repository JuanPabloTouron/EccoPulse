#include "ppg_processing.h"


#define IR_UPPER_THRESHOLD 50000U
#define IR_LOWER_THRESHOLD 40000U

#define PPG_RAW_BUFFER_CAPACITY       32U
#define PPG_PROCESSED_BUFFER_CAPACITY 32U

static sample_frame_s raw_storage[PPG_RAW_BUFFER_CAPACITY];
static sample_frame_s processed_storage[PPG_PROCESSED_BUFFER_CAPACITY];

static circular_buffer_s raw_ppg_buffer;
static circular_buffer_s processed_ppg_buffer;

bool ppg_buffers_init(){
	bool raw_ok = circular_buffer_init(&raw_ppg_buffer,raw_storage,PPG_RAW_BUFFER_CAPACITY,sizeof(sample_frame_s));
	bool processed_ok = circular_buffer_init(&processed_ppg_buffer,processed_storage,PPG_PROCESSED_BUFFER_CAPACITY,sizeof(sample_frame_s));
	return raw_ok && processed_ok;
}

void ppg_process_sample(const sample_frame_s *input,sample_frame_s *output){
	*output = *input;
}

bool ppg_raw_push(const sample_frame_s *sample){
	return circular_buffer_push(&raw_ppg_buffer,sample);
}

bool ppg_processed_push(const sample_frame_s *sample){
	return circular_buffer_push(&processed_ppg_buffer,sample);
}

bool ppg_raw_pop(sample_frame_s *sample){
	return circular_buffer_pop(&raw_ppg_buffer,sample);
}

bool ppg_processed_pop(sample_frame_s *sample){
	return circular_buffer_pop(&processed_ppg_buffer,sample);
}

bool finger_signal_present(uint32_t ir){
	return ir >= IR_UPPER_THRESHOLD;
}

bool finger_signal_absent(uint32_t ir)
{
	return ir <= IR_LOWER_THRESHOLD;
}
