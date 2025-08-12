################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/BLE.c \
../Core/Src/IRfile.c \
../Core/Src/IRremote.c \
../Core/Src/Icons.c \
../Core/Src/SDcard.c \
../Core/Src/USB.c \
../Core/Src/WiFi.c \
../Core/Src/irPronto.c \
../Core/Src/irSend.c \
../Core/Src/ir_Aiwa.c \
../Core/Src/ir_Denon.c \
../Core/Src/ir_Dish.c \
../Core/Src/ir_JVC.c \
../Core/Src/ir_LG.c \
../Core/Src/ir_Mitsubishi.c \
../Core/Src/ir_NEC.c \
../Core/Src/ir_Panasonic.c \
../Core/Src/ir_RC5_RC6.c \
../Core/Src/ir_Samsung.c \
../Core/Src/ir_Sanyo.c \
../Core/Src/ir_Sharp.c \
../Core/Src/ir_Sony.c \
../Core/Src/ir_Template.c \
../Core/Src/ir_Whynter.c \
../Core/Src/keyboardik.c \
../Core/Src/main.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c 

C_DEPS += \
./Core/Src/BLE.d \
./Core/Src/IRfile.d \
./Core/Src/IRremote.d \
./Core/Src/Icons.d \
./Core/Src/SDcard.d \
./Core/Src/USB.d \
./Core/Src/WiFi.d \
./Core/Src/irPronto.d \
./Core/Src/irSend.d \
./Core/Src/ir_Aiwa.d \
./Core/Src/ir_Denon.d \
./Core/Src/ir_Dish.d \
./Core/Src/ir_JVC.d \
./Core/Src/ir_LG.d \
./Core/Src/ir_Mitsubishi.d \
./Core/Src/ir_NEC.d \
./Core/Src/ir_Panasonic.d \
./Core/Src/ir_RC5_RC6.d \
./Core/Src/ir_Samsung.d \
./Core/Src/ir_Sanyo.d \
./Core/Src/ir_Sharp.d \
./Core/Src/ir_Sony.d \
./Core/Src/ir_Template.d \
./Core/Src/ir_Whynter.d \
./Core/Src/keyboardik.d \
./Core/Src/main.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d 

OBJS += \
./Core/Src/BLE.o \
./Core/Src/IRfile.o \
./Core/Src/IRremote.o \
./Core/Src/Icons.o \
./Core/Src/SDcard.o \
./Core/Src/USB.o \
./Core/Src/WiFi.o \
./Core/Src/irPronto.o \
./Core/Src/irSend.o \
./Core/Src/ir_Aiwa.o \
./Core/Src/ir_Denon.o \
./Core/Src/ir_Dish.o \
./Core/Src/ir_JVC.o \
./Core/Src/ir_LG.o \
./Core/Src/ir_Mitsubishi.o \
./Core/Src/ir_NEC.o \
./Core/Src/ir_Panasonic.o \
./Core/Src/ir_RC5_RC6.o \
./Core/Src/ir_Samsung.o \
./Core/Src/ir_Sanyo.o \
./Core/Src/ir_Sharp.o \
./Core/Src/ir_Sony.o \
./Core/Src/ir_Template.o \
./Core/Src/ir_Whynter.o \
./Core/Src/keyboardik.o \
./Core/Src/main.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I"C:/Users/Eugen/STM32CubeIDE/workspace_1.16.0/ani/Drivers/OLED" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/HID/Inc -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Core/Src/main.o: ../Core/Src/main.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I"C:/Users/Eugen/STM32CubeIDE/workspace_1.16.0/ani/Drivers/OLED" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/HID/Inc -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -v -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/BLE.cyclo ./Core/Src/BLE.d ./Core/Src/BLE.o ./Core/Src/BLE.su ./Core/Src/IRfile.cyclo ./Core/Src/IRfile.d ./Core/Src/IRfile.o ./Core/Src/IRfile.su ./Core/Src/IRremote.cyclo ./Core/Src/IRremote.d ./Core/Src/IRremote.o ./Core/Src/IRremote.su ./Core/Src/Icons.cyclo ./Core/Src/Icons.d ./Core/Src/Icons.o ./Core/Src/Icons.su ./Core/Src/SDcard.cyclo ./Core/Src/SDcard.d ./Core/Src/SDcard.o ./Core/Src/SDcard.su ./Core/Src/USB.cyclo ./Core/Src/USB.d ./Core/Src/USB.o ./Core/Src/USB.su ./Core/Src/WiFi.cyclo ./Core/Src/WiFi.d ./Core/Src/WiFi.o ./Core/Src/WiFi.su ./Core/Src/irPronto.cyclo ./Core/Src/irPronto.d ./Core/Src/irPronto.o ./Core/Src/irPronto.su ./Core/Src/irSend.cyclo ./Core/Src/irSend.d ./Core/Src/irSend.o ./Core/Src/irSend.su ./Core/Src/ir_Aiwa.cyclo ./Core/Src/ir_Aiwa.d ./Core/Src/ir_Aiwa.o ./Core/Src/ir_Aiwa.su ./Core/Src/ir_Denon.cyclo ./Core/Src/ir_Denon.d ./Core/Src/ir_Denon.o ./Core/Src/ir_Denon.su ./Core/Src/ir_Dish.cyclo ./Core/Src/ir_Dish.d ./Core/Src/ir_Dish.o ./Core/Src/ir_Dish.su ./Core/Src/ir_JVC.cyclo ./Core/Src/ir_JVC.d ./Core/Src/ir_JVC.o ./Core/Src/ir_JVC.su ./Core/Src/ir_LG.cyclo ./Core/Src/ir_LG.d ./Core/Src/ir_LG.o ./Core/Src/ir_LG.su ./Core/Src/ir_Mitsubishi.cyclo ./Core/Src/ir_Mitsubishi.d ./Core/Src/ir_Mitsubishi.o ./Core/Src/ir_Mitsubishi.su ./Core/Src/ir_NEC.cyclo ./Core/Src/ir_NEC.d ./Core/Src/ir_NEC.o ./Core/Src/ir_NEC.su ./Core/Src/ir_Panasonic.cyclo ./Core/Src/ir_Panasonic.d ./Core/Src/ir_Panasonic.o ./Core/Src/ir_Panasonic.su ./Core/Src/ir_RC5_RC6.cyclo ./Core/Src/ir_RC5_RC6.d ./Core/Src/ir_RC5_RC6.o ./Core/Src/ir_RC5_RC6.su ./Core/Src/ir_Samsung.cyclo ./Core/Src/ir_Samsung.d ./Core/Src/ir_Samsung.o ./Core/Src/ir_Samsung.su ./Core/Src/ir_Sanyo.cyclo ./Core/Src/ir_Sanyo.d ./Core/Src/ir_Sanyo.o ./Core/Src/ir_Sanyo.su ./Core/Src/ir_Sharp.cyclo ./Core/Src/ir_Sharp.d ./Core/Src/ir_Sharp.o ./Core/Src/ir_Sharp.su ./Core/Src/ir_Sony.cyclo ./Core/Src/ir_Sony.d ./Core/Src/ir_Sony.o ./Core/Src/ir_Sony.su ./Core/Src/ir_Template.cyclo ./Core/Src/ir_Template.d ./Core/Src/ir_Template.o ./Core/Src/ir_Template.su ./Core/Src/ir_Whynter.cyclo ./Core/Src/ir_Whynter.d ./Core/Src/ir_Whynter.o ./Core/Src/ir_Whynter.su ./Core/Src/keyboardik.cyclo ./Core/Src/keyboardik.d ./Core/Src/keyboardik.o ./Core/Src/keyboardik.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su

.PHONY: clean-Core-2f-Src

