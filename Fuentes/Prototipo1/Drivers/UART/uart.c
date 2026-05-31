#include "uart.h"
#include <stdio.h>
#include <string.h>

extern USART_HandleTypeDef husart2;

void uart_send_string(const char *str)
{
    HAL_USART_Transmit(&husart2, (uint8_t*)str, (uint16_t)strlen(str), HAL_MAX_DELAY);
}


void uart_send_sample(const ppg_sample_t *sample){
	char buffer[128];

	int len = sprintf(buffer,
			"%lu,%lu,%lu\r\n",
			sample->timestamp_us,
			sample->red,
			sample->ir);

	if (len > 0) {
		HAL_USART_Transmit(&husart2, (uint8_t*)buffer, (uint16_t)len, HAL_MAX_DELAY);
	}
}
