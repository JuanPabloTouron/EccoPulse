#ifndef UART_H
#define UART_H

#include "main.h"
#include "ppg_types.h"

void uart_send_string(const char *str);

//Uso tres funciones separadas porque por ahora no tengo que decolar los frames de un buffer
void uart_send_sample(const sample_frame_s *sample);
void uart_send_state(app_state_e state);
void uart_send_error(app_error_e error);

#endif
