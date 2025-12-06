################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/Src/fastled.cpp \
../Core/Src/gyro.cpp \
../Core/Src/helper.cpp \
../Core/Src/io.cpp \
../Core/Src/main.cpp \
../Core/Src/motor.cpp \
../Core/Src/oled.cpp \
../Core/Src/sensor.cpp \
../Core/Src/servo.cpp \
../Core/Src/task1.cpp \
../Core/Src/task2.cpp \
../Core/Src/task3.cpp \
../Core/Src/task4.cpp \
../Core/Src/task5.cpp \
../Core/Src/task_helper.cpp 

C_SRCS += \
../Core/Src/ssd1306.c \
../Core/Src/ssd1306_fonts.c \
../Core/Src/ssd1306_tests.c \
../Core/Src/stm32h7xx_hal_msp.c \
../Core/Src/stm32h7xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32h7xx.c 

C_DEPS += \
./Core/Src/ssd1306.d \
./Core/Src/ssd1306_fonts.d \
./Core/Src/ssd1306_tests.d \
./Core/Src/stm32h7xx_hal_msp.d \
./Core/Src/stm32h7xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32h7xx.d 

OBJS += \
./Core/Src/fastled.o \
./Core/Src/gyro.o \
./Core/Src/helper.o \
./Core/Src/io.o \
./Core/Src/main.o \
./Core/Src/motor.o \
./Core/Src/oled.o \
./Core/Src/sensor.o \
./Core/Src/servo.o \
./Core/Src/ssd1306.o \
./Core/Src/ssd1306_fonts.o \
./Core/Src/ssd1306_tests.o \
./Core/Src/stm32h7xx_hal_msp.o \
./Core/Src/stm32h7xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32h7xx.o \
./Core/Src/task1.o \
./Core/Src/task2.o \
./Core/Src/task3.o \
./Core/Src/task4.o \
./Core/Src/task5.o \
./Core/Src/task_helper.o 

CPP_DEPS += \
./Core/Src/fastled.d \
./Core/Src/gyro.d \
./Core/Src/helper.d \
./Core/Src/io.d \
./Core/Src/main.d \
./Core/Src/motor.d \
./Core/Src/oled.d \
./Core/Src/sensor.d \
./Core/Src/servo.d \
./Core/Src/task1.d \
./Core/Src/task2.d \
./Core/Src/task3.d \
./Core/Src/task4.d \
./Core/Src/task5.d \
./Core/Src/task_helper.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.cpp Core/Src/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m7 -std=gnu++14 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I../Drivers/VL53L0X/inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I../Drivers/VL53L0X/inc -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/fastled.cyclo ./Core/Src/fastled.d ./Core/Src/fastled.o ./Core/Src/fastled.su ./Core/Src/gyro.cyclo ./Core/Src/gyro.d ./Core/Src/gyro.o ./Core/Src/gyro.su ./Core/Src/helper.cyclo ./Core/Src/helper.d ./Core/Src/helper.o ./Core/Src/helper.su ./Core/Src/io.cyclo ./Core/Src/io.d ./Core/Src/io.o ./Core/Src/io.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/motor.cyclo ./Core/Src/motor.d ./Core/Src/motor.o ./Core/Src/motor.su ./Core/Src/oled.cyclo ./Core/Src/oled.d ./Core/Src/oled.o ./Core/Src/oled.su ./Core/Src/sensor.cyclo ./Core/Src/sensor.d ./Core/Src/sensor.o ./Core/Src/sensor.su ./Core/Src/servo.cyclo ./Core/Src/servo.d ./Core/Src/servo.o ./Core/Src/servo.su ./Core/Src/ssd1306.cyclo ./Core/Src/ssd1306.d ./Core/Src/ssd1306.o ./Core/Src/ssd1306.su ./Core/Src/ssd1306_fonts.cyclo ./Core/Src/ssd1306_fonts.d ./Core/Src/ssd1306_fonts.o ./Core/Src/ssd1306_fonts.su ./Core/Src/ssd1306_tests.cyclo ./Core/Src/ssd1306_tests.d ./Core/Src/ssd1306_tests.o ./Core/Src/ssd1306_tests.su ./Core/Src/stm32h7xx_hal_msp.cyclo ./Core/Src/stm32h7xx_hal_msp.d ./Core/Src/stm32h7xx_hal_msp.o ./Core/Src/stm32h7xx_hal_msp.su ./Core/Src/stm32h7xx_it.cyclo ./Core/Src/stm32h7xx_it.d ./Core/Src/stm32h7xx_it.o ./Core/Src/stm32h7xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32h7xx.cyclo ./Core/Src/system_stm32h7xx.d ./Core/Src/system_stm32h7xx.o ./Core/Src/system_stm32h7xx.su ./Core/Src/task1.cyclo ./Core/Src/task1.d ./Core/Src/task1.o ./Core/Src/task1.su ./Core/Src/task2.cyclo ./Core/Src/task2.d ./Core/Src/task2.o ./Core/Src/task2.su ./Core/Src/task3.cyclo ./Core/Src/task3.d ./Core/Src/task3.o ./Core/Src/task3.su ./Core/Src/task4.cyclo ./Core/Src/task4.d ./Core/Src/task4.o ./Core/Src/task4.su ./Core/Src/task5.cyclo ./Core/Src/task5.d ./Core/Src/task5.o ./Core/Src/task5.su ./Core/Src/task_helper.cyclo ./Core/Src/task_helper.d ./Core/Src/task_helper.o ./Core/Src/task_helper.su

.PHONY: clean-Core-2f-Src

