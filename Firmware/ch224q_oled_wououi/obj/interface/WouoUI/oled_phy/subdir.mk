################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../interface/WouoUI/oled_phy/OLED.c \
../interface/WouoUI/oled_phy/OLED_Fonts.c \
../interface/WouoUI/oled_phy/OLED_driver.c 

C_DEPS += \
./interface/WouoUI/oled_phy/OLED.d \
./interface/WouoUI/oled_phy/OLED_Fonts.d \
./interface/WouoUI/oled_phy/OLED_driver.d 

OBJS += \
./interface/WouoUI/oled_phy/OLED.o \
./interface/WouoUI/oled_phy/OLED_Fonts.o \
./interface/WouoUI/oled_phy/OLED_driver.o 

DIR_OBJS += \
./interface/WouoUI/oled_phy/*.o \

DIR_DEPS += \
./interface/WouoUI/oled_phy/*.d \

DIR_EXPANDS += \
./interface/WouoUI/oled_phy/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
interface/WouoUI/oled_phy/%.o: ../interface/WouoUI/oled_phy/%.c $(FLAGS_C_FILE)
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/debug" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/User" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/key" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

