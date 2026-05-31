#ifndef UART_H
#define UART_H

#include "main.h"
#include "ppg_types.h"

void uart_send_string(const char *str);
void uart_send_sample(const ppg_sample_t *sample);

#endif
