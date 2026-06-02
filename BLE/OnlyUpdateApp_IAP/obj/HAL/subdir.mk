################################################################################
# MRS Version: 2.2.26
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
c:/Users/25397/Desktop/BLE/BLE/HAL/MCU.c \
c:/Users/25397/Desktop/BLE/BLE/HAL/RTC.c \
c:/Users/25397/Desktop/BLE/BLE/HAL/SLEEP.c 

C_DEPS += \
./HAL/MCU.d \
./HAL/RTC.d \
./HAL/SLEEP.d 

OBJS += \
./HAL/MCU.o \
./HAL/RTC.o \
./HAL/SLEEP.o 

DIR_OBJS += \
./HAL/*.o \

DIR_DEPS += \
./HAL/*.d \

DIR_EXPANDS += \
./HAL/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
HAL/MCU.o: c:/Users/25397/Desktop/BLE/BLE/HAL/MCU.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DBLE_BUFF_MAX_LEN=251 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Startup" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/APP/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Profile/include" -I"c:/Users/25397/Desktop/BLE/SRC/StdPeriphDriver/inc" -I"c:/Users/25397/Desktop/BLE/BLE/HAL/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Ld" -I"c:/Users/25397/Desktop/BLE/BLE/LIB" -I"c:/Users/25397/Desktop/BLE/SRC/RVMSIS" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
HAL/RTC.o: c:/Users/25397/Desktop/BLE/BLE/HAL/RTC.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DBLE_BUFF_MAX_LEN=251 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Startup" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/APP/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Profile/include" -I"c:/Users/25397/Desktop/BLE/SRC/StdPeriphDriver/inc" -I"c:/Users/25397/Desktop/BLE/BLE/HAL/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Ld" -I"c:/Users/25397/Desktop/BLE/BLE/LIB" -I"c:/Users/25397/Desktop/BLE/SRC/RVMSIS" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
HAL/SLEEP.o: c:/Users/25397/Desktop/BLE/BLE/HAL/SLEEP.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DBLE_BUFF_MAX_LEN=251 -DCH59xBLE_ROM=1 -DLIB_FLASH_BASE_ADDRESSS=0x00040000 -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Startup" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/APP/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Profile/include" -I"c:/Users/25397/Desktop/BLE/SRC/StdPeriphDriver/inc" -I"c:/Users/25397/Desktop/BLE/BLE/HAL/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_IAP/Ld" -I"c:/Users/25397/Desktop/BLE/BLE/LIB" -I"c:/Users/25397/Desktop/BLE/SRC/RVMSIS" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

