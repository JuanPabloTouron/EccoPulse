/**
 * @file app.h
 * @brief Declaraciones para las funciones y las constantes de la aplicación.
 *
 * Contiene declaraciones de las funciones que van a ser utilizadas para la
 * aplicación principal.
 */

#ifndef APP_H
#define APP_H


/**
 * @brief Definición de la frecuencia de muestreo de la señal de PPG.
 */
#define APP_SAMPLE_PERIOD_MS 10U

/**
 * @brief Definición del tiempo de detección de dedo.
 */
#define APP_FINGER_DETECTION_MS 1000U

/**
 * @brief Definición del timeout de reinicialización.
 */
#define APP_ERROR_INITIALIZING_TIMEOUT_MS 3000U

/**
 * @function app_init
 * @brief Función que inicializa la aplicación. Setea la FSM en INICIALIZANDO e inicia el timer.
 * @param None
 * @retval None
 */
void app_init(void);

/**
 * @function app_run
 * @brief Función que revisa el estado de la FSM cada 10 ms y ejecuta las actividades de cada estado.
 * @param None
 * @retval None
 */
void app_run(void);

#endif
