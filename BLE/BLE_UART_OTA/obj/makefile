################################################################################
# MRS Version: 2.1.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include StdPeriphDriver/subdir.mk
-include Startup/subdir.mk
-include RVMSIS/subdir.mk
-include Profile/subdir.mk
-include LIB/subdir.mk
-include HAL/subdir.mk
-include APP/ble_uart_service/subdir.mk
-include APP/app_drv_fifo/subdir.mk
-include APP/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
BLE_UART_OTA.hex \

SECONDARY_LIST += \
BLE_UART_OTA.lst \

SECONDARY_SIZE += \
BLE_UART_OTA.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: BLE_UART_OTA.elf secondary-outputs

# Tool invocations
BLE_UART_OTA.elf: $(OBJS) $(USER_OBJS)
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -T "d:/project/version2/version1.2/SRC/Ld/Link.ld" -nostartfiles -Xlinker --gc-sections -L"d:\project\version2\version1.2\BLE\BLE_UART_OTA" -L"d:/project/version2/version1.2/BLE/LIB" -L"d:/project/version2/version1.2/SRC/StdPeriphDriver" -Xlinker --print-memory-usage -Wl,-Map,"BLE_UART_OTA.map" --specs=nano.specs --specs=nosys.specs -o "BLE_UART_OTA.elf" $(OBJS) $(USER_OBJS) $(LIBS)
BLE_UART_OTA.hex: BLE_UART_OTA.elf
	@	riscv-none-embed-objcopy -O ihex "BLE_UART_OTA.elf" "BLE_UART_OTA.hex"
BLE_UART_OTA.lst: BLE_UART_OTA.elf
	@	riscv-none-embed-objdump --source --all-headers --demangle --line-numbers --wide "BLE_UART_OTA.elf" > "BLE_UART_OTA.lst"
BLE_UART_OTA.siz: BLE_UART_OTA.elf
	riscv-none-embed-size --format=berkeley "BLE_UART_OTA.elf"

# Other Targets
clean:
	-$(RM) $(OBJS)$(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE)$(S_DEPS)$(S_UPPER_DEPS)$(ASM_DEPS)$(ASM_UPPER_DEPS)$(C_DEPS) BLE_UART_OTA.elf

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets