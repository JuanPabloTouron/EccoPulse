#include "app.h"
#include "ppg_types.h"
#include "main.h"
#include "uart.h"
#include "max30102.h"

extern TIM_HandleTypeDef htim2;

#define APP_SAMPLE_PERIOD_MS 10U

void app_init(){
	HAL_TIM_Base_Start(&htim2);

	max30102_init();
}

void app_run(){
	static uint32_t last_sample_ms = 0;
	uint32_t now_ms = HAL_GetTick();

	if ((uint32_t)(now_ms - last_sample_ms) < APP_SAMPLE_PERIOD_MS) {
		return;
	}
	last_sample_ms += APP_SAMPLE_PERIOD_MS;

	ppg_sample_t sample;
	if(max30102_read_sample(&sample.red,&sample.ir)){
		sample.timestamp_us = TIM2->CNT;
		uart_send_sample(&sample);
	}
}
