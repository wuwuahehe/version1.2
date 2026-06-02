################################################################################
# MRS Version: 2.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../APP/ble_uart_service/ble_uart_service_16bit.c 

C_DEPS += \
./APP/ble_uart_service/ble_uart_service_16bit.d 

OBJS += \
./APP/ble_uart_service/ble_uart_service_16bit.o 



# Each subdirectory must supply rules for building sources it contributes
APP/ble_uart_service/%.o: ../APP/ble_uart_service/%.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
