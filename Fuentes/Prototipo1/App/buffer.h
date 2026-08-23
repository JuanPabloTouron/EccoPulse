#ifndef BUFFER_H
#define BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @typedef circular_buffer_s
 * @brief Estructura de datos de un buffer circular.
 *
 * Contiene toda la información necesaria para el buffer circular
 */
typedef struct {
    uint8_t *storage;			/**< Dirrección inicial de memoria donde se guardan los elementos */
    size_t capacity;			/**< Cantidad de elementos que puede guardar el buffer */
    size_t item_size;			/**< Tamaño en bytes de cada elemento*/
    size_t head;				/**< Índice donde se escribirá el próximo elemento */
    size_t tail;				/**< Índice donde se almacena el elemento más antiguo */
    size_t count;				/**< Cantidad de elementos almacenados actualmente */
    uint32_t overwritten_items; /**< Cantidad de elementos sobrescritos por overflow */
} circular_buffer_s;

/**
 * @function circular_buffer_init
 * @brief Función que inicializa un buffer circular
 * @param buffer: puntero al buffer circular
 * @param storage: puntero al lugar donde se van a almacenar los elementos del buffer
 * @param capacity: cantidad máxima de items que puede contener el buffer
 * @param item_size: tamaño en bytes de cada uno de los items
 * @retval true si el buffer se inicializa correctamente
 * @retval false si alguno de los parámetros pasados es incorrecto
 */
bool circular_buffer_init(circular_buffer_s *buffer,void *storage,size_t capacity,size_t item_size);

/**
 * @function circular_buffer_push
 * @brief Función que agrega un elemento a un buffer circular
 * @param buffer: puntero al buffer circular
 * @param item: elemento a guardar en el buffer
 * @retval true si el elemento puede guardarse correctamente
 * @retval false si alguno de los parámetros pasados es incorrecto o el buffer no está inicializado
 */
bool circular_buffer_push(circular_buffer_s *buffer,const void *item);

/**
 * @function circular_buffer_pop
 * @brief Función que toma el elemento más antiguo del buffer
 * @param buffer: puntero al buffer circular
 * @param item: puntero a la dirección de memoria donde guardar el elemento extraído
 * @retval true si el elemento puede extraerse correctamente
 * @retval false si el buffer está vacío o no está inicializado
 */
bool circular_buffer_pop(circular_buffer_s *buffer,void *item);

/**
 * @function circular_buffer_is_empty
 * @brief Función que indica si el buffer está vacío
 * @param buffer: puntero al buffer circular
 * @retval true si el buffer está vacío o no existe
 * @retval false si el buffer tiene elementos almacenados
 */
bool circular_buffer_is_empty(const circular_buffer_s *buffer);

/**
 * @function circular_buffer_is_full
 * @brief Función que indica si el buffer está lleno
 * @param buffer: puntero al buffer circular
 * @retval true si el buffer existe, está incializado y está lleno
 * @retval false en caso contrario
 */
bool circular_buffer_is_full(const circular_buffer_s *buffer);

/**
 * @function circular_buffer_count
 * @brief Función que indica la cantidad de elementos del buffer
 * @param buffer: puntero al buffer circular
 * @retval 0U si el buffer no existe o no está inicializado
 * @retval cantidad de elementos del buffer en caso contrario
 */
size_t circular_buffer_count(const circular_buffer_s *buffer);

/**
 * @function circular_buffer_clear
 * @brief Función que vacía el buffer
 * @param buffer: puntero al buffer circular
 */
void circular_buffer_clear(circular_buffer_s *buffer);

#endif
