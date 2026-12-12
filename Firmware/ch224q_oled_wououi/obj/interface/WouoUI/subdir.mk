################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../interface/WouoUI/WouoUI.c \
../interface/WouoUI/WouoUI_gfx.c \
../interface/WouoUI/WouoUI_pd.c \
../interface/WouoUI/WouoUI_port.c 

C_DEPS += \
./interface/WouoUI/WouoUI.d \
./interface/WouoUI/WouoUI_gfx.d \
./interface/WouoUI/WouoUI_pd.d \
./interface/WouoUI/WouoUI_port.d 

OBJS += \
./interface/WouoUI/WouoUI.o \
./interface/WouoUI/WouoUI_gfx.o \
./interface/WouoUI/WouoUI_pd.o \
./interface/WouoUI/WouoUI_port.o 

DIR_OBJS += \
./interface/WouoUI/*.o \

DIR_DEPS += \
./interface/WouoUI/*.d \

DIR_EXPANDS += \
./interface/WouoUI/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
interface/WouoUI/%.o: ../interface/WouoUI/%.c $(FLAGS_C_FILE)
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/debug" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/User" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/key" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

