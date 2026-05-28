#ifndef UART_H
#define UART_H

#include "ppg_types.h"

void uart_send_string(char *str);
void uart_send_sample(ppg_sample_t *sample);

#endif
