################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Utils/ring_buffer/ring_buffer.c 

OBJS += \
./Utils/ring_buffer/ring_buffer.o 

C_DEPS += \
./Utils/ring_buffer/ring_buffer.d 


# Each subdirectory must supply rules for building sources it contributes
Utils/ring_buffer/%.o Utils/ring_buffer/%.su Utils/ring_buffer/%.cyclo: ../Utils/ring_buffer/%.c Utils/ring_buffer/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../App/app_init -I../App/config -I../App/heartbeat -I../App/cmd_parser -I../Bsp/bsp_time -I../Bsp/bsp_relay -I../Bsp/bsp_tim2_pwm -I../Bsp/bsp_led -I../Bsp/bsp_usart1 -I../Bsp/bsp_reset_info -I../Utils/ring_buffer -I../Utils/log -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Utils-2f-ring_buffer

clean-Utils-2f-ring_buffer:
	-$(RM) ./Utils/ring_buffer/ring_buffer.cyclo ./Utils/ring_buffer/ring_buffer.d ./Utils/ring_buffer/ring_buffer.o ./Utils/ring_buffer/ring_buffer.su

.PHONY: clean-Utils-2f-ring_buffer

