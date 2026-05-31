#include "app.h"
#include "ppg_types.h"
#include "main.h"
#include "uart.h"
#include "max30102.h"

extern TIM_HandleTypeDef htim2;

void app_init(){
	HAL_TIM_Base_Start(&htim2);

	max30102_init();
}

void app_run(){
	ppg_sample_t sample;
	if(max30102_read_sample(&sample.red,&sample.ir)){
		sample.timestamp_us = TIM2->CNT;
		uart_send_sample(&sample);
	}
}
