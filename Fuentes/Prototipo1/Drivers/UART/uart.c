#include "uart.h"
#include <stdio.h>
#include <string.h>

extern USART_HandleTypeDef husart2;

void uart_send_string(const char *str)
{
    HAL_USART_Transmit(&husart2, (uint8_t*)str, (uint16_t)strlen(str), HAL_MAX_DELAY);
}


void uart_send_sample(const sample_frame_s *sample){
	char buffer[128];

	int len = snprintf(buffer,sizeof(buffer),"M,%lu,%lu,%lu\r\n",sample->timestamp_us,sample->red,sample->ir);

	if (len > 0) {
		HAL_USART_Transmit(&husart2,(uint8_t*)buffer,(uint16_t)len,HAL_MAX_DELAY);
	}
}


void uart_send_state(app_state_e state)
{
    char buffer[32];

    int len = snprintf(buffer,sizeof(buffer),"S,%u\r\n",(unsigned int)state);

    if (len > 0 && len < sizeof(buffer)) {
        HAL_USART_Transmit(&husart2,(uint8_t *)buffer,(uint16_t)len,HAL_MAX_DELAY);
    }
}

void uart_send_error(app_error_e error)
{
    char buffer[32];

    int len = snprintf(buffer,sizeof(buffer),"E,%u\r\n",(unsigned int)error);

    if (len > 0 && len < sizeof(buffer)) {
        HAL_USART_Transmit(&husart2,(uint8_t *)buffer,(uint16_t)len,HAL_MAX_DELAY);
    }
}
