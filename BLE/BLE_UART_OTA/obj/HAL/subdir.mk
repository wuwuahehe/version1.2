################################################################################
# MRS Version: 2.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
d:/project/version2/version1.2/BLE/HAL/MCU.c \
d:/project/version2/version1.2/BLE/HAL/RTC.c \
d:/project/version2/version1.2/BLE/HAL/SLEEP.c 

C_DEPS += \
./HAL/MCU.d \
./HAL/RTC.d \
./HAL/SLEEP.d 

OBJS += \
./HAL/MCU.o \
./HAL/RTC.o \
./HAL/SLEEP.o 



# Each subdirectory must supply rules for building sources it contributes
HAL/MCU.o: d:/project/version2/version1.2/BLE/HAL/MCU.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
HAL/RTC.o: d:/project/version2/version1.2/BLE/HAL/RTC.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
HAL/SLEEP.o: d:/project/version2/version1.2/BLE/HAL/SLEEP.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

