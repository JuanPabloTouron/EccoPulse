#include "ppg_processing.h"
#include "app.h"
#include "main.h"
#include "uart.h"
#include "max30102.h"

extern TIM_HandleTypeDef htim2;

/**
 * @brief Objeto de estado de tipo app_state_e
 */
static app_state_e state;

/**
 * @brief Objeto de error de tipo app_error_e
 */
static app_error_e error;

/**
 * @brief Timer desde que arrancó la condición
 */
static uint32_t condition_start_ms;

/**
 * @brief Flag para saber si se está contando el tiempo para la condición
 */
static bool condition_timing;

/**
 * @brief Timer desde que se entró al estado actual
 */
static uint32_t state_entry_ms;

/**
 * @function app_reset_condition_timer
 * @brief Función que resetea el timer de condición
 */
static void app_reset_condition_timer(void)
{
    condition_timing = false;
    condition_start_ms = 0U;
}

/**
 * @function app_condition_held
 * @brief Función que revisa si una condición se mantiene durante duration_ms milisegundos
 * @param condition: booleano que indica si la condición se está cumpliendo
 * @param duration_ms: duración en ms durante la cual se tiene que mantener la condición
 * @param now_ms: momento actual en ms
 * @retval true si la condición se cumplió durante duration_ms
 * @retval false si la condición no se cumplió durante duration_ms
 */
static bool app_condition_held(bool condition,uint32_t duration_ms,uint32_t now_ms)
{
    if (!condition) {
        condition_timing = false;
        return false;
    }

    if (!condition_timing) {
        condition_timing = true;
        condition_start_ms = now_ms;
        return false;
    }

    return (uint32_t)(now_ms - condition_start_ms) >= duration_ms;
}

/**
 * @function app_change_state
 * @brief Función que cambia el estado de la FSM, reinicia el contador de estado y envia el estado por UART
 * @param new_state: estado al que pasa la FSM
 */
static void app_change_state(app_state_e new_state)
{
    if (state == new_state) {
        return;
    }

    state = new_state;
    state_entry_ms = HAL_GetTick();

    app_reset_condition_timer();
    uart_send_state(state);
}

static void app_raise_error(app_error_e new_error)
{
    error = new_error;
    app_change_state(APP_STATE_ERROR);
    uart_send_error(error);
}

/**
 * @function app_run_initializing
 * @brief Función que se ejecuta mientras la FSM está en INITIALIZING
 */
static void app_run_initializing(){
	max30102_status_e status = max30102_init();

	if (status != MAX30102_STATUS_OK) {
		app_raise_error(APP_INITIALIZING_ERROR);
		return;
	}

	if (!ppg_buffers_init()){
		app_raise_error(BUFFER_INITIALIZATION_ERROR);
		return;
	}

	app_change_state(APP_STATE_WAITING);
}

/**
 * @function app_run_waiting
 * @brief Función que se ejecuta mientras la FSM está en WAITING
 */
static void app_run_waiting(void)
{
    sample_frame_s sample;
    uint32_t now_ms = HAL_GetTick();
    max30102_status_e status = max30102_read_sample(&sample.red, &sample.ir);

    switch(status)
    {
    case MAX30102_STATUS_OK:
    	{
    	bool present = finger_signal_present(sample.ir);
		if (app_condition_held(present,APP_FINGER_DETECTION_MS,now_ms))
		{
			app_change_state(APP_STATE_MEASURING);
			return;
		}
		break;
		}
    case MAX30102_STATUS_NO_DATA:
    	return;
    case MAX30102_STATUS_I2C_ERROR:
    case MAX30102_STATUS_INVALID_ARGUMENT:
    default:
    	app_raise_error(APP_I2C_ERROR);
    	return;
    }
}

/**
 * @function app_run_measuring
 * @brief Función que se ejecuta mientras la FSM está en MEASURING
 */
static void app_run_measuring(void)
{
	sample_frame_s raw_sample;
	sample_frame_s processed_sample;
	uint32_t now_ms = HAL_GetTick();
	max30102_status_e status = max30102_read_sample(&raw_sample.red, &raw_sample.ir);

    switch(status) {
    case MAX30102_STATUS_OK:
    	{
    	bool absent = finger_signal_absent(raw_sample.ir);
		if (app_condition_held(absent,APP_FINGER_DETECTION_MS,now_ms)){
			app_change_state(APP_STATE_WAITING);
			return;
		}
		raw_sample.timestamp_us = TIM2->CNT;
		ppg_raw_push(&raw_sample);
		ppg_raw_pop(&raw_sample);
		ppg_process_sample(&raw_sample,&processed_sample);
		ppg_processed_push(&processed_sample);
		if (ppg_processed_pop(&processed_sample)){
			uart_send_sample(&processed_sample);
		};
		break;
		}
    case MAX30102_STATUS_NO_DATA:
    	return;
    case MAX30102_STATUS_I2C_ERROR:
    case MAX30102_STATUS_INVALID_ARGUMENT:
    default:
    	app_raise_error(APP_I2C_ERROR);
    	return;
	}
}

/**
 * @function app_run_error
 * @brief Función que se ejecuta mientras la FSM está en ERROR
 */
static void app_run_error(void){
	uint32_t now_ms = HAL_GetTick();

	if ((now_ms - state_entry_ms)>=APP_ERROR_INITIALIZING_TIMEOUT_MS){
		app_change_state(APP_STATE_INITIALIZING);
		return;
	}
}

void app_init(){
	app_change_state(APP_STATE_INITIALIZING);
	HAL_TIM_Base_Start(&htim2);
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
