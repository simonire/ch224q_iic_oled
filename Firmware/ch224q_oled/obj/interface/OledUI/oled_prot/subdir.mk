################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../interface/OledUI/oled_prot/OLED_UI.c \
../interface/OledUI/oled_prot/OLED_UI_Driver.c \
../interface/OledUI/oled_prot/OLED_UI_MenuData.c 

C_DEPS += \
./interface/OledUI/oled_prot/OLED_UI.d \
./interface/OledUI/oled_prot/OLED_UI_Driver.d \
./interface/OledUI/oled_prot/OLED_UI_MenuData.d 

OBJS += \
./interface/OledUI/oled_prot/OLED_UI.o \
./interface/OledUI/oled_prot/OLED_UI_Driver.o \
./interface/OledUI/oled_prot/OLED_UI_MenuData.o 

DIR_OBJS += \
./interface/OledUI/oled_prot/*.o \

DIR_DEPS += \
./interface/OledUI/oled_prot/*.d \

DIR_EXPANDS += \
./interface/OledUI/oled_prot/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
interface/OledUI/oled_prot/%.o: ../interface/OledUI/oled_prot/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/debug" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/User" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/oled" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/key" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_prot" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_user" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

