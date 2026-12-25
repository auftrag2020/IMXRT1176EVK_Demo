################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include xip/subdir.mk
-include video/subdir.mk
-include vglite/font/mcufont/decoder/subdir.mk
-include vglite/font/subdir.mk
-include vglite/VGLiteKernel/rtos/subdir.mk
-include vglite/VGLiteKernel/subdir.mk
-include vglite/VGLite/rtos/subdir.mk
-include vglite/VGLite/subdir.mk
-include utilities/subdir.mk
-include touchpanel/subdir.mk
-include startup/subdir.mk
-include source/subdir.mk
-include freertos/freertos-kernel/portable/MemMang/subdir.mk
-include freertos/freertos-kernel/portable/GCC/ARM_CM4F/subdir.mk
-include freertos/freertos-kernel/subdir.mk
-include drivers/subdir.mk
-include device/subdir.mk
-include component/uart/subdir.mk
-include component/lists/subdir.mk
-include board/subdir.mk
-include GeneratedCode/subdir.mk
-include EmbeddedWizard/TargetSpecific/evkmimxrt1170/subdir.mk
-include EmbeddedWizard/PlatformPackage/evkmimxrt1170/RTE/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := evkmimxrt1170_ew_gui_dashboard
BUILD_ARTIFACT_EXTENSION := axf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: evkmimxrt1170_ew_gui_dashboard.axf

# Tool invocations
evkmimxrt1170_ew_gui_dashboard.axf: $(OBJS) $(USER_OBJS) makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: MCU Linker'
	arm-none-eabi-gcc -nostdlib -L"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\EmbeddedWizard\PlatformPackage\evkmimxrt1170\RTE" -L"C:\Users\siwei\Desktop\SWE\NXP\MCUXpressoIDE_11.7.1_9221\evkmimxrt1170_ew_gui_dashboard\EmbeddedWizard\PlatformPackage\evkmimxrt1170\RGB565" -Xlinker -Map="evkmimxrt1170_ew_gui_dashboard.map" -Xlinker --gc-sections -Xlinker -print-memory-usage -Xlinker --sort-section=alignment -Xlinker --cref -mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -T evkmimxrt1170_ew_gui_dashboard_Debug.ld -o "evkmimxrt1170_ew_gui_dashboard.axf" $(OBJS) $(USER_OBJS) $(LIBS) -lewrte-m7-gcc -lewgfx-m7-r90-gcc
	@echo 'Finished building target: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) evkmimxrt1170_ew_gui_dashboard.axf
	-@echo ' '

post-build:
	-@echo 'Performing post-build steps'
	-arm-none-eabi-size "evkmimxrt1170_ew_gui_dashboard.axf"; # arm-none-eabi-objcopy -v -O binary "evkmimxrt1170_ew_gui_dashboard.axf" "evkmimxrt1170_ew_gui_dashboard.bin" ; # checksum -p MIMXRT1176xxxxx -d "evkmimxrt1170_ew_gui_dashboard.bin";
	-@echo ' '

.PHONY: all clean dependents main-build post-build

-include ../makefile.targets
