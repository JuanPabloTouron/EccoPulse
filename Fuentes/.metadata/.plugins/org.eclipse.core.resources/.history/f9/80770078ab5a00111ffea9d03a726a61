#include "uart.h"
#include <stdio.h>
#include <string.h>

extern USART_HandleTypeDef husart2;

void uart_send_string(char *str)
{
    HAL_UART_Transmit(&husart2, (uint8_t*)str, strlen(str), HAL_MAX_DELAY);
}


void uart_send_sample(ppg_sample_t *sample){
	char buffer[128];

	int len = sprintf(buffer,
			"%lu,%lu,%lu\r\n",
			sample->timestamp_us,
			sample->red,
			sample->ir);

	HAL_UART_Transmit(&husart2, (uint8_t*)buffer, len, HAL_MAX_DELAY);
}
