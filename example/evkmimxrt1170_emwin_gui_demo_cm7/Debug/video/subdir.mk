################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../video/fsl_dc_fb_elcdif.c \
../video/fsl_dc_fb_lcdifv2.c \
../video/fsl_hx8394.c \
../video/fsl_mipi_dsi_cmd.c \
../video/fsl_rm68191.c \
../video/fsl_rm68200.c \
../video/fsl_video_common.c 

C_DEPS += \
./video/fsl_dc_fb_elcdif.d \
./video/fsl_dc_fb_lcdifv2.d \
./video/fsl_hx8394.d \
./video/fsl_mipi_dsi_cmd.d \
./video/fsl_rm68191.d \
./video/fsl_rm68200.d \
./video/fsl_video_common.d 

OBJS += \
./video/fsl_dc_fb_elcdif.o \
./video/fsl_dc_fb_lcdifv2.o \
./video/fsl_hx8394.o \
./video/fsl_mipi_dsi_cmd.o \
./video/fsl_rm68191.o \
./video/fsl_rm68200.o \
./video/fsl_video_common.o 


# Each subdirectory must supply rules for building sources it contributes
video/%.o: ../video/%.c video/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DXIP_BOOT_HEADER_DCD_ENABLE=1 -DUSE_SDRAM -DDATA_SECTION_IS_CACHEABLE=1 -DCPU_MIMXRT1176DVMAA_cm7 -DSDK_DEBUGCONSOLE=1 -DXIP_EXTERNAL_FLASH=1 -DXIP_BOOT_HEADER_ENABLE=1 -DFSL_SDK_DRIVER_QUICK_ACCESS_ENABLE=1 -DSDK_I2C_BASED_COMPONENT_USED=1 -DMCUXPRESSO_SDK -DCPU_MIMXRT1176DVMAA -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\source" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\drivers" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\touchpanel" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\video" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\utilities" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\emwin\emWin_header" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\emwin\emWin_Config" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\device" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\component\uart" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\component\lists" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\startup" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\xip" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\board" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\CMSIS" -I"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_emwin_gui_demo_cm7\evkmimxrt1170\emwin_examples\emwin_gui_demo\cm7" -O0 -fno-common -g3 -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-video

clean-video:
	-$(RM) ./video/fsl_dc_fb_elcdif.d ./video/fsl_dc_fb_elcdif.o ./video/fsl_dc_fb_lcdifv2.d ./video/fsl_dc_fb_lcdifv2.o ./video/fsl_hx8394.d ./video/fsl_hx8394.o ./video/fsl_mipi_dsi_cmd.d ./video/fsl_mipi_dsi_cmd.o ./video/fsl_rm68191.d ./video/fsl_rm68191.o ./video/fsl_rm68200.d ./video/fsl_rm68200.o ./video/fsl_video_common.d ./video/fsl_video_common.o

.PHONY: clean-video

