################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../board/debug/debug.c 

C_DEPS += \
./board/debug/debug.d 

OBJS += \
./board/debug/debug.o 

DIR_OBJS += \
./board/debug/*.o \

DIR_DEPS += \
./board/debug/*.d \

DIR_EXPANDS += \
./board/debug/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
board/debug/%.o: ../board/debug/%.c $(FLAGS_C_FILE)
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/debug" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/User" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/key" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

