#include "max30102.h"

extern I2C_HandleTypeDef hi2c1;

bool max30102_read_reg(uint8_t reg, uint8_t *data)
{
    if(HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDR, reg, I2C_MEMADD_SIZE_8BIT, data, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        return false;
    }
    return true;
}

bool max30102_write_reg(uint8_t reg, uint8_t data)
{
    if(HAL_I2C_Mem_Write(&hi2c1, MAX30102_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        return false;
    }
    return true;
}

bool max30102_init(void){
	//Resetear -> escribir 0x40 en el registro 0x09
	if (!max30102_write_reg(0x09, 0x40)) {
		return false;
	}
	HAL_Delay(10);

	//Limpiar la FIFO -> escribir 0x00 en los registros 0x04, 1410x05 y 0x06
	if (!max30102_write_reg(0x04,0x00) ||
		!max30102_write_reg(0x05,0x00) ||
		!max30102_write_reg(0x06,0x00)) {
		return false;
	}

	// Sin promediado: con SR=100 SPS entrega una muestra cada 10 ms.
	if (!max30102_write_reg(0x08,0x0F)) {
		return false;
	}

	//FS de 100, ADC de 18 bits, ancho de pulso de 411us -> escribir 0x47 en el registro 0x0A
	if (!max30102_write_reg(0x0A,0x47)) {
		return false;
	}

	//Configurar la corriente en 7mA -> escribir 0x24 en los registros 0x0C (RED) y 0x0D (IR)
	if (!max30102_write_reg(0x0C,0x24) ||
		!max30102_write_reg(0x0D,0x24)) {
		return false;
	}

	//Habilitar el sensor en modo SpO2 con R e IR -> escribir 0x03 en el registro 0x09
	return max30102_write_reg(0x09,0x03);
}

bool max30102_read_sample(uint32_t *red, uint32_t *ir){
	uint8_t wr_ptr;
	uint8_t rd_ptr;

	uint8_t fifo_data[6];

	max30102_read_reg(0x04, &wr_ptr);
	max30102_read_reg(0x06, &rd_ptr);

	if(wr_ptr == rd_ptr){
		return false;
	}

	if(HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDR, 0x07, I2C_MEMADD_SIZE_8BIT, fifo_data, 6, HAL_MAX_DELAY) != HAL_OK)
	    {
	        return false;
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

	return true;
}

