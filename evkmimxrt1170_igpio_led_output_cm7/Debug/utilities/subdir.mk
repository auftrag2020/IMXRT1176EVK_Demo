################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../utilities/fsl_assert.c \
../utilities/fsl_debug_console.c \
../utilities/fsl_str.c 

C_DEPS += \
./utilities/fsl_assert.d \
./utilities/fsl_debug_console.d \
./utilities/fsl_str.d 

OBJS += \
./utilities/fsl_assert.o \
./utilities/fsl_debug_console.o \
./utilities/fsl_str.o 


# Each subdirectory must supply rules for building sources it contributes
utilities/%.o: ../utilities/%.c utilities/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MIMXRT1176DVMAA -DCPU_MIMXRT1176DVMAA_cm7 -DSDK_DEBUGCONSOLE=1 -DXIP_EXTERNAL_FLASH=1 -DXIP_BOOT_HEADER_ENABLE=1 -DMCUXPRESSO_SDK -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\source" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\utilities" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\drivers" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\device" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\component\uart" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\component\lists" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\startup" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\xip" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\CMSIS" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\board" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_igpio_led_output_cm7\evkmimxrt1170\driver_examples\gpio\led_output\cm7" -O0 -fno-common -g3 -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-utilities

clean-utilities:
	-$(RM) ./utilities/fsl_assert.d ./utilities/fsl_assert.o ./utilities/fsl_debug_console.d ./utilities/fsl_debug_console.o ./utilities/fsl_str.d ./utilities/fsl_str.o

.PHONY: clean-utilities

