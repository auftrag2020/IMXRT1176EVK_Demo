################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../component/uart/fsl_adapter_lpuart.c 

C_DEPS += \
./component/uart/fsl_adapter_lpuart.d 

OBJS += \
./component/uart/fsl_adapter_lpuart.o 


# Each subdirectory must supply rules for building sources it contributes
component/uart/%.o: ../component/uart/%.c component/uart/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MIMXRT1176DVMAA -DCPU_MIMXRT1176DVMAA_cm4 -DSDK_DEBUGCONSOLE=1 -DXIP_BOOT_HEADER_ENABLE=0 -DMCUXPRESSO_SDK -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\source" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\utilities" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\drivers" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\device" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\component\uart" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\component\lists" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\startup" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\xip" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\CMSIS" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\board" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm4\evkmimxrt1170\driver_examples\gpio\led_output\cm4" -O0 -fno-common -g3 -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-component-2f-uart

clean-component-2f-uart:
	-$(RM) ./component/uart/fsl_adapter_lpuart.d ./component/uart/fsl_adapter_lpuart.o

.PHONY: clean-component-2f-uart

