#include "app.h"
#include "ppg_types.h"
#include "main.h"
#include "uart.h"
#include "max30102.h"
#include "finger_detection.h"

extern TIM_HandleTypeDef htim2;

#define APP_SAMPLE_PERIOD_MS 10U



app_state_e state;
app_error_e error;

void app_init(){
	state = APP_STATE_INITIALIZING;
	HAL_TIM_Base_Start(&htim2);
}

static void app_change_state(app_state_e new_state)
{
    if (state == new_state) {
        return;
    }

    state = new_state;
    uart_send_state(state);
}

static void app_run_initializing(){
	if (max30102_init()) {
		app_change_state(APP_STATE_MEASURING);
		//state = APP_STATE_WAITING;
	} else {
		app_change_state(APP_STATE_ERROR);
	}
}

static void app_run_waiting(void)
{
    sample_frame_s sample;

    if (!max30102_read_sample(&sample.red, &sample.ir)) {
        return;
    }

    if (finger_detected(sample.ir)) {
        app_change_state(APP_STATE_MEASURING);
    }
}

static void app_run_measuring(){
	sample_frame_s sample;

	if (!max30102_read_sample(&sample.red,&sample.ir)){
		return;
	}

	if (!finger_detected(sample.ir)){
		app_change_state(APP_STATE_WAITING);
		return;
	}

	sample.timestamp_us = TIM2->CNT;
	uart_send_sample(&sample);
}

static void app_run_error(){
	//Identificar el error
	//Informarlo por UART
	//Cambiar de estado (a INITIALIZING por TIMEOUT por ejemplo)
}

void app_run(){

	static uint32_t last_run_ms;
	uint32_t now_ms = HAL_GetTick();

	if ((uint32_t)(now_ms - last_run_ms) < APP_SAMPLE_PERIOD_MS) {
		return;
	}
	last_run_ms = now_ms;

	switch(state){
	case APP_STATE_INITIALIZING:
		app_run_initializing();
		break;
	case APP_STATE_WAITING:
		app_run_waiting();
		break;
	case APP_STATE_MEASURING:
		app_run_measuring();
		break;
	case APP_STATE_ERROR:
		app_run_error();
		break;
	default:
		break;
	}
}
