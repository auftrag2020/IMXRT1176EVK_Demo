################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_clock.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_console.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_display.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_event.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_inout.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_system.c \
../EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_touch.c 

C_DEPS += \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_clock.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_console.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_display.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_event.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_inout.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_system.d \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_touch.d 

OBJS += \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_clock.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_console.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_display.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_event.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_inout.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_system.o \
./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_touch.o 


# Each subdirectory must supply rules for building sources it contributes
EmbeddedWizard/TargetSpecific/evkmimxrt1170/%.o: ../EmbeddedWizard/TargetSpecific/evkmimxrt1170/%.c EmbeddedWizard/TargetSpecific/evkmimxrt1170/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MIMXRT1176DVMAA -DCPU_MIMXRT1176DVMAA_cm7 -DXIP_BOOT_HEADER_DCD_ENABLE=1 -DUSE_SDRAM -DDATA_SECTION_IS_CACHEABLE=1 -DSDK_DEBUGCONSOLE=1 -DXIP_EXTERNAL_FLASH=1 -DXIP_BOOT_HEADER_ENABLE=1 -DSKIP_SYSCLK_INIT -DEW_SURFACE_ROTATION=90 -DEW_USE_FREE_RTOS=1 -DEW_FRAME_BUFFER_COLOR_FORMAT=EW_FRAME_BUFFER_COLOR_FORMAT_RGB565 -DFSL_SDK_DRIVER_QUICK_ACCESS_ENABLE=1 -DSDK_I2C_BASED_COMPONENT_USED=1 -DVG_COMMAND_CALL=1 -DVG_TARGET_FAST_CLEAR=0 -DSDK_OS_FREE_RTOS -DMCUXPRESSO_SDK -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\source" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\drivers" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\touchpanel" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\video" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\utilities" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\inc" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\font" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\font\mcufont\decoder" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\VGLite\rtos" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\VGLiteKernel" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\vglite\VGLiteKernel\rtos" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\EmbeddedWizard\TargetSpecific\evkmimxrt1170" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\EmbeddedWizard\PlatformPackage\evkmimxrt1170\RGB565" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\EmbeddedWizard\PlatformPackage\evkmimxrt1170\RTE" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\device" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\component\uart" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\component\lists" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\startup" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\xip" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\board" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\CMSIS" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\freertos\freertos-kernel\include" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\freertos\freertos-kernel\portable\GCC\ARM_CM4F" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\GeneratedCode" -O2 -fno-common -g3 -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-EmbeddedWizard-2f-TargetSpecific-2f-evkmimxrt1170

clean-EmbeddedWizard-2f-TargetSpecific-2f-evkmimxrt1170:
	-$(RM) ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_clock.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_clock.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_console.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_console.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_display.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_display.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_event.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_event.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_inout.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_inout.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_system.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_system.o ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_touch.d ./EmbeddedWizard/TargetSpecific/evkmimxrt1170/ew_bsp_touch.o

.PHONY: clean-EmbeddedWizard-2f-TargetSpecific-2f-evkmimxrt1170

