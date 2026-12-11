################################################################################
# MRS Version: 2.4.0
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
board/debug/%.o: ../board/debug/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/debug" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/User" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/oled" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/key" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_prot" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_user" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

