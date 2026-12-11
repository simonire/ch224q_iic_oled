################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../board/core_riscv.c 

C_DEPS += \
./board/core_riscv.d 

S_UPPER_SRCS += \
../board/startup_ch32v30x_D8C.S 

S_UPPER_DEPS += \
./board/startup_ch32v30x_D8C.d 

OBJS += \
./board/core_riscv.o \
./board/startup_ch32v30x_D8C.o 

DIR_OBJS += \
./board/*.o \

DIR_DEPS += \
./board/*.d \

DIR_EXPANDS += \
./board/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
board/%.o: ../board/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/debug" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/User" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/oled" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/key" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_prot" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_user" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

board/%.o: ../board/%.S
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -x assembler-with-cpp -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

