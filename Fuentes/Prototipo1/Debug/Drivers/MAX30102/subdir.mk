################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/MAX30102/max30102.c 

OBJS += \
./Drivers/MAX30102/max30102.o 

C_DEPS += \
./Drivers/MAX30102/max30102.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/MAX30102/%.o Drivers/MAX30102/%.su Drivers/MAX30102/%.cyclo: ../Drivers/MAX30102/%.c Drivers/MAX30102/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I../App -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/MAX30102 -I../Drivers/UART -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-MAX30102

clean-Drivers-2f-MAX30102:
	-$(RM) ./Drivers/MAX30102/max30102.cyclo ./Drivers/MAX30102/max30102.d ./Drivers/MAX30102/max30102.o ./Drivers/MAX30102/max30102.su

.PHONY: clean-Drivers-2f-MAX30102

