################################################################################
# MRS Version: 2.1.1
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../interface/key/key.c 

C_DEPS += \
./interface/key/key.d 

OBJS += \
./interface/key/key.o 



# Each subdirectory must supply rules for building sources it contributes
interface/key/%.o: ../interface/key/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -fdump-rtl-expand -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"e:/TestList/ch224q/CH32V305_CH224AQ/board" -I"e:/TestList/ch224q/CH32V305_CH224AQ/board/debug" -I"e:/TestList/ch224q/CH32V305_CH224AQ/board/peripheral/inc" -I"e:/TestList/ch224q/CH32V305_CH224AQ/User" -I"e:/TestList/ch224q/CH32V305_CH224AQ/interface/oled" -I"e:/TestList/ch224q/CH32V305_CH224AQ/interface/key" -I"e:/TestList/ch224q/CH32V305_CH224AQ/interface/pd_induce" -I"e:/TestList/ch224q/CH32V305_CH224AQ/interface/OledUI/oled_phy" -I"e:/TestList/ch224q/CH32V305_CH224AQ/interface/OledUI/oled_prot" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
