################################################################################
# MRS Version: 2.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../APP/peripheral.c \
../APP/peripheral_main.c \
../APP/sleep_manger.c 

C_DEPS += \
./APP/peripheral.d \
./APP/peripheral_main.d \
./APP/sleep_manger.d 

OBJS += \
./APP/peripheral.o \
./APP/peripheral_main.o \
./APP/sleep_manger.o 



# Each subdirectory must supply rules for building sources it contributes
APP/%.o: ../APP/%.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
