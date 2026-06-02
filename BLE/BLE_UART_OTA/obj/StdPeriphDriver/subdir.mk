################################################################################
# MRS Version: 2.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_adc.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_clk.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_flash.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_gpio.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_i2c.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_lcd.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_pwr.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_sys.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_timer0.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_uart1.c \
d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_uart3.c 

C_DEPS += \
./StdPeriphDriver/CH59x_adc.d \
./StdPeriphDriver/CH59x_clk.d \
./StdPeriphDriver/CH59x_flash.d \
./StdPeriphDriver/CH59x_gpio.d \
./StdPeriphDriver/CH59x_i2c.d \
./StdPeriphDriver/CH59x_lcd.d \
./StdPeriphDriver/CH59x_pwr.d \
./StdPeriphDriver/CH59x_sys.d \
./StdPeriphDriver/CH59x_timer0.d \
./StdPeriphDriver/CH59x_uart1.d \
./StdPeriphDriver/CH59x_uart3.d 

OBJS += \
./StdPeriphDriver/CH59x_adc.o \
./StdPeriphDriver/CH59x_clk.o \
./StdPeriphDriver/CH59x_flash.o \
./StdPeriphDriver/CH59x_gpio.o \
./StdPeriphDriver/CH59x_i2c.o \
./StdPeriphDriver/CH59x_lcd.o \
./StdPeriphDriver/CH59x_pwr.o \
./StdPeriphDriver/CH59x_sys.o \
./StdPeriphDriver/CH59x_timer0.o \
./StdPeriphDriver/CH59x_uart1.o \
./StdPeriphDriver/CH59x_uart3.o 



# Each subdirectory must supply rules for building sources it contributes
StdPeriphDriver/CH59x_adc.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_adc.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_clk.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_clk.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_flash.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_flash.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_gpio.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_gpio.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_i2c.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_i2c.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_lcd.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_lcd.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_pwr.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_pwr.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_sys.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_sys.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_timer0.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_timer0.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_uart1.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_uart1.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
StdPeriphDriver/CH59x_uart3.o: d:/project/version2/version1.2/SRC/StdPeriphDriver/CH59x_uart3.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH592 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"d:/project/version2/version1.2/SRC/Startup" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/include" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/Profile/include" -I"d:/project/version2/version1.2/SRC/StdPeriphDriver/inc" -I"d:/project/version2/version1.2/BLE/HAL/include" -I"d:/project/version2/version1.2/BLE/LIB" -I"d:/project/version2/version1.2/SRC/RVMSIS" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/app_drv_fifo" -I"d:/project/version2/version1.2/BLE/BLE_UART_OTA/APP/ble_uart_service" -I"d:/project/version2/version1.2/SRC/Ld" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

