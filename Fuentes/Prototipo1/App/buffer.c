#include "buffer.h"
#include <string.h>

bool circular_buffer_init(circular_buffer_s *buffer,void *storage,size_t capacity,size_t item_size){

	if (buffer == NULL||storage == NULL||capacity ==0U||item_size==0U){
		return false;
	}

	buffer->storage = (uint8_t *)storage;
	buffer->capacity = capacity;
	buffer->item_size = item_size;
	buffer->head = 0U;
	buffer->tail = 0U;
	buffer->count = 0U;
	buffer->overwritten_items = 0U;
	return true;
}

bool circular_buffer_push(circular_buffer_s *buffer,const void *item){
	if (buffer == NULL||item == NULL||buffer->storage == NULL||buffer->capacity ==0U||buffer->item_size==0U){
		return false;
	}
	uint8_t *destination = buffer->storage + buffer->head*buffer->item_size;
	memcpy(destination,item,buffer->item_size);

	buffer->head = (buffer->head + 1U) % buffer->capacity;

	if (buffer->count == buffer->capacity){
		buffer->tail = (buffer->tail + 1U) % buffer->capacity;
		buffer->overwritten_items++;
	} else {
		buffer->count++;
	}
	return true;
}

bool circular_buffer_pop(circular_buffer_s *buffer,void *item){
	if (buffer == NULL||item==NULL||buffer->storage == NULL||buffer->capacity ==0U||buffer->item_size==0U){
		return false;
	}

	if (buffer->count == 0U){
		return false;
	}

	uint8_t *source = buffer->storage + buffer->tail*buffer->item_size;
	memcpy(item,source,buffer->item_size);
	buffer->tail = (buffer->tail + 1U) % buffer->capacity;
	buffer->count--;
	return true;
}

bool circular_buffer_is_empty(const circular_buffer_s *buffer){
	return buffer == NULL || buffer->count==0U;
}

bool circular_buffer_is_full(const circular_buffer_s *buffer){
	return buffer!=NULL && buffer->capacity!=0U && buffer->count==buffer->capacity;
}

size_t circular_buffer_count(const circular_buffer_s *buffer){
	if (buffer==NULL){
		return 0U;
	}
	return buffer->count;
}

void circular_buffer_clear(circular_buffer_s *buffer){
	if (buffer == NULL){
		return;
	}

	buffer->head = 0U;
	buffer->tail = 0U;
	buffer->count = 0U;
	buffer->overwritten_items = 0U;
}
