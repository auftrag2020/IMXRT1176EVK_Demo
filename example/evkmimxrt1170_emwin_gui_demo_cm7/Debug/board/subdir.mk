################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../board/board.c \
../board/clock_config.c \
../board/dcd.c \
../board/display_support.c \
../board/emwin_support.c \
../board/pin_mux.c \
../board/xmcd.c 

C_DEPS += \
./board/board.d \
./board/clock_config.d \
./board/dcd.d \
./board/display_support.d \
./board/emwin_support.d \
./board/pin_mux.d \
./board/xmcd.d 

OBJS += \
./board/board.o \
./board/clock_config.o \
./board/dcd.o \
./board/display_support.o \
./board/emwin_support.o \
./board/pin_mux.o \
./board/xmcd.o 


# Each subdirectory must supply rules for building sources it contributes
board/%.o: ../board/%.c board/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DXIP_BOOT_HEADER_DCD_ENABLE=1 -DUSE_SDRAM -DDATA_SECTION_IS_CACHEABLE=1 -DCPU_MIMXRT1176DVMAA_cm7 -DSDK_DEBUGCONSOLE=1 -DXIP_EXTERNAL_FLASH=1 -DXIP_BOOT_HEADER_ENABLE=1 -DFSL_SDK_DRIVER_QUICK_ACCESS_ENABLE=1 -DSDK_I2C_BASED_COMPONENT_USED=1 -DMCUXPRESSO_SDK -DCPU_MIMXRT1176DVMAA -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\source" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\drivers" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\touchpanel" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\video" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\utilities" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\emwin\emWin_header" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\emwin\emWin_Config" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\device" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\component\uart" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\component\lists" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\startup" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\xip" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\board" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\CMSIS" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\evkmimxrt1170\emwin_examples\emwin_gui_demo\cm7" -O0 -fno-common -g3 -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-board

clean-board:
	-$(RM) ./board/board.d ./board/board.o ./board/clock_config.d ./board/clock_config.o ./board/dcd.d ./board/dcd.o ./board/display_support.d ./board/display_support.o ./board/emwin_support.d ./board/emwin_support.o ./board/pin_mux.d ./board/pin_mux.o ./board/xmcd.d ./board/xmcd.o

.PHONY: clean-board

