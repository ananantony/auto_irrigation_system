################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../App/heartbeat/heartbeat.c 

OBJS += \
./App/heartbeat/heartbeat.o 

C_DEPS += \
./App/heartbeat/heartbeat.d 


# Each subdirectory must supply rules for building sources it contributes
App/heartbeat/%.o App/heartbeat/%.su App/heartbeat/%.cyclo: ../App/heartbeat/%.c App/heartbeat/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../App/app_init -I../App/config -I../App/heartbeat -I../App/cmd_parser -I../Bsp/bsp_time -I../Bsp/bsp_relay -I../Bsp/bsp_tim2_pwm -I../Bsp/bsp_led -I../Bsp/bsp_usart1 -I../Bsp/bsp_reset_info -I../Utils/ring_buffer -I../Utils/log -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-App-2f-heartbeat

clean-App-2f-heartbeat:
	-$(RM) ./App/heartbeat/heartbeat.cyclo ./App/heartbeat/heartbeat.d ./App/heartbeat/heartbeat.o ./App/heartbeat/heartbeat.su

.PHONY: clean-App-2f-heartbeat

