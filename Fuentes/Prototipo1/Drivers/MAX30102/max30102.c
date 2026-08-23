#include "max30102.h"

extern I2C_HandleTypeDef hi2c1;

static max30102_status_e max30102_read_reg(uint8_t reg, uint8_t *data)
{
    if(HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDR, reg, I2C_MEMADD_SIZE_8BIT, data, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        return MAX30102_STATUS_I2C_ERROR;
    }
    return MAX30102_STATUS_OK;
}

static max30102_status_e max30102_write_reg(uint8_t reg, uint8_t data)
{
    if(HAL_I2C_Mem_Write(&hi2c1, MAX30102_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        return MAX30102_STATUS_I2C_ERROR;
    }
    return MAX30102_STATUS_OK;
}

max30102_status_e max30102_init(void){
	//Resetear -> escribir 0x40 en el registro 0x09
	max30102_status_e status = max30102_write_reg(0x09, 0x40);
	if (status != MAX30102_STATUS_OK) {
		return status;
	}
	HAL_Delay(10);

	//Limpiar la FIFO -> escribir 0x00 en los registros 0x04, 0x05 y 0x06
	status = max30102_write_reg(0x04,0x00);
	if (status != MAX30102_STATUS_OK){
		return status;
	}
	status = max30102_write_reg(0x05,0x00);
	if (status != MAX30102_STATUS_OK){
		return status;
	}
	status = max30102_write_reg(0x06,0x00);
	if (status != MAX30102_STATUS_OK){
		return status;
	}

	// Sin promediado: con SR=100 SPS entrega una muestra cada 10 ms.
	status = max30102_write_reg(0x08,0x0F);
	if (status != MAX30102_STATUS_OK) {
		return status;
	}

	//FS de 100, ADC de 18 bits, ancho de pulso de 411us -> escribir 0x47 en el registro 0x0A
	status = max30102_write_reg(0x0A,0x47);
	if (status != MAX30102_STATUS_OK) {
		return status;
	}

	//Configurar la corriente en 7mA -> escribir 0x24 en los registros 0x0C (RED) y 0x0D (IR)
	status = max30102_write_reg(0x0C,0x24);
	if (status != MAX30102_STATUS_OK){
		return status;
	}
	status = max30102_write_reg(0x0D,0x24);
	if (status != MAX30102_STATUS_OK){
		return status;
	}

	//Habilitar el sensor en modo SpO2 con R e IR -> escribir 0x03 en el registro 0x09
	return max30102_write_reg(0x09,0x03);
}

max30102_status_e max30102_read_sample(uint32_t *red, uint32_t *ir){

	if (red == NULL || ir == NULL){
		return MAX30102_STATUS_INVALID_ARGUMENT;
	}

	uint8_t wr_ptr;
	uint8_t rd_ptr;

	uint8_t fifo_data[6];


	max30102_status_e status = max30102_read_reg(0x04, &wr_ptr);
	if (status != MAX30102_STATUS_OK){
		return status;
	}

	status = max30102_read_reg(0x06, &rd_ptr);
	if (status != MAX30102_STATUS_OK){
		return status;
	}

	if(wr_ptr == rd_ptr){
		return MAX30102_STATUS_NO_DATA;
	}

	if(HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDR, 0x07, I2C_MEMADD_SIZE_8BIT, fifo_data, 6, HAL_MAX_DELAY) != HAL_OK)
	{
		return MAX30102_STATUS_I2C_ERROR;
	}

	// Reconstruir RED (18 bits)
	*red = ((uint32_t)fifo_data[0] << 16) |
		   ((uint32_t)fifo_data[1] << 8)  |
			(uint32_t)fifo_data[2];

	*red &= 0x3FFFF;

	// Reconstruir IR (18 bits)
	*ir = ((uint32_t)fifo_data[3] << 16) |
		  ((uint32_t)fifo_data[4] << 8)  |
		   (uint32_t)fifo_data[5];

	*ir &= 0x3FFFF;

	return MAX30102_STATUS_OK;
}

