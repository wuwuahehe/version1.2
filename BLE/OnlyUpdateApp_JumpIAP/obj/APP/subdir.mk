################################################################################
# MRS Version: 2.2.26
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../APP/peripheral_main.c 

C_DEPS += \
./APP/peripheral_main.d 

OBJS += \
./APP/peripheral_main.o 

DIR_OBJS += \
./APP/*.o \

DIR_DEPS += \
./APP/*.d \

DIR_EXPANDS += \
./APP/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
APP/%.o: ../APP/%.c
	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -g -DDEBUG=1 -DCH59xBLE_ROM=1 -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_JumpIAP/Startup" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_JumpIAP/APP/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_JumpIAP/Profile/include" -I"c:/Users/25397/Desktop/BLE/SRC/StdPeriphDriver/inc" -I"c:/Users/25397/Desktop/BLE/BLE/HAL/include" -I"c:/Users/25397/Desktop/BLE/BLE/OnlyUpdateApp_JumpIAP/Ld" -I"c:/Users/25397/Desktop/BLE/BLE/LIB" -I"c:/Users/25397/Desktop/BLE/SRC/RVMSIS" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

