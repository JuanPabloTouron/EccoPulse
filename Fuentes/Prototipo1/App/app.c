#include "app.h"
#include "ppg_types.h"
#include "main.h"
#include "uart.h"
#include "max30102.h"
#include "finger_detection.h"

extern TIM_HandleTypeDef htim2;

#define APP_SAMPLE_PERIOD_MS 10U

typedef enum {
    APP_STATE_INITIALIZING,
    APP_STATE_WAITING,
    APP_STATE_MEASURING,
    APP_STATE_ERROR
} app_state_t;

typedef enum{
	APP_INITIALIZING_ERROR,
	APP_SAMPLE_ERROR
} app_error_t;

app_state_t state;
app_error_t error;

void app_init(){
	state = APP_STATE_INITIALIZING;
	HAL_TIM_Base_Start(&htim2);
}

static void app_run_initializing(){
	if (max30102_init()) {
		state = APP_STATE_MEASURING;
		//state = APP_STATE_WAITING;
	} else {
		state = APP_STATE_ERROR;
	}
}

static void app_run_waiting(void)
{
    ppg_sample_t sample;

    if (!max30102_read_sample(&sample.red, &sample.ir)) {
        return;
    }

    if (finger_detected(sample.ir)) {
        state = APP_STATE_MEASURING;
    }
}

static void app_run_measuring(){
	ppg_sample_t sample;

	if (!max30102_read_sample(&sample.red,&sample.ir)){
		return;
	}

	if (!finger_detected(sample.ir)){
		state = APP_STATE_WAITING;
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
