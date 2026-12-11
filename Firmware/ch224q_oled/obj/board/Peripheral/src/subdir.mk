################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../board/peripheral/src/ch32v30x_adc.c \
../board/peripheral/src/ch32v30x_bkp.c \
../board/peripheral/src/ch32v30x_can.c \
../board/peripheral/src/ch32v30x_crc.c \
../board/peripheral/src/ch32v30x_dac.c \
../board/peripheral/src/ch32v30x_dbgmcu.c \
../board/peripheral/src/ch32v30x_dma.c \
../board/peripheral/src/ch32v30x_dvp.c \
../board/peripheral/src/ch32v30x_eth.c \
../board/peripheral/src/ch32v30x_exti.c \
../board/peripheral/src/ch32v30x_flash.c \
../board/peripheral/src/ch32v30x_fsmc.c \
../board/peripheral/src/ch32v30x_gpio.c \
../board/peripheral/src/ch32v30x_i2c.c \
../board/peripheral/src/ch32v30x_iwdg.c \
../board/peripheral/src/ch32v30x_misc.c \
../board/peripheral/src/ch32v30x_opa.c \
../board/peripheral/src/ch32v30x_pwr.c \
../board/peripheral/src/ch32v30x_rcc.c \
../board/peripheral/src/ch32v30x_rng.c \
../board/peripheral/src/ch32v30x_rtc.c \
../board/peripheral/src/ch32v30x_sdio.c \
../board/peripheral/src/ch32v30x_spi.c \
../board/peripheral/src/ch32v30x_tim.c \
../board/peripheral/src/ch32v30x_usart.c \
../board/peripheral/src/ch32v30x_wwdg.c 

C_DEPS += \
./board/peripheral/src/ch32v30x_adc.d \
./board/peripheral/src/ch32v30x_bkp.d \
./board/peripheral/src/ch32v30x_can.d \
./board/peripheral/src/ch32v30x_crc.d \
./board/peripheral/src/ch32v30x_dac.d \
./board/peripheral/src/ch32v30x_dbgmcu.d \
./board/peripheral/src/ch32v30x_dma.d \
./board/peripheral/src/ch32v30x_dvp.d \
./board/peripheral/src/ch32v30x_eth.d \
./board/peripheral/src/ch32v30x_exti.d \
./board/peripheral/src/ch32v30x_flash.d \
./board/peripheral/src/ch32v30x_fsmc.d \
./board/peripheral/src/ch32v30x_gpio.d \
./board/peripheral/src/ch32v30x_i2c.d \
./board/peripheral/src/ch32v30x_iwdg.d \
./board/peripheral/src/ch32v30x_misc.d \
./board/peripheral/src/ch32v30x_opa.d \
./board/peripheral/src/ch32v30x_pwr.d \
./board/peripheral/src/ch32v30x_rcc.d \
./board/peripheral/src/ch32v30x_rng.d \
./board/peripheral/src/ch32v30x_rtc.d \
./board/peripheral/src/ch32v30x_sdio.d \
./board/peripheral/src/ch32v30x_spi.d \
./board/peripheral/src/ch32v30x_tim.d \
./board/peripheral/src/ch32v30x_usart.d \
./board/peripheral/src/ch32v30x_wwdg.d 

OBJS += \
./board/peripheral/src/ch32v30x_adc.o \
./board/peripheral/src/ch32v30x_bkp.o \
./board/peripheral/src/ch32v30x_can.o \
./board/peripheral/src/ch32v30x_crc.o \
./board/peripheral/src/ch32v30x_dac.o \
./board/peripheral/src/ch32v30x_dbgmcu.o \
./board/peripheral/src/ch32v30x_dma.o \
./board/peripheral/src/ch32v30x_dvp.o \
./board/peripheral/src/ch32v30x_eth.o \
./board/peripheral/src/ch32v30x_exti.o \
./board/peripheral/src/ch32v30x_flash.o \
./board/peripheral/src/ch32v30x_fsmc.o \
./board/peripheral/src/ch32v30x_gpio.o \
./board/peripheral/src/ch32v30x_i2c.o \
./board/peripheral/src/ch32v30x_iwdg.o \
./board/peripheral/src/ch32v30x_misc.o \
./board/peripheral/src/ch32v30x_opa.o \
./board/peripheral/src/ch32v30x_pwr.o \
./board/peripheral/src/ch32v30x_rcc.o \
./board/peripheral/src/ch32v30x_rng.o \
./board/peripheral/src/ch32v30x_rtc.o \
./board/peripheral/src/ch32v30x_sdio.o \
./board/peripheral/src/ch32v30x_spi.o \
./board/peripheral/src/ch32v30x_tim.o \
./board/peripheral/src/ch32v30x_usart.o \
./board/peripheral/src/ch32v30x_wwdg.o 

DIR_OBJS += \
./board/peripheral/src/*.o \

DIR_DEPS += \
./board/peripheral/src/*.d \

DIR_EXPANDS += \
./board/peripheral/src/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
board/peripheral/src/%.o: ../board/peripheral/src/%.c
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/debug" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/User" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/oled" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/key" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_prot" -I"d:/Studio/高速数据屏幕总线/5-外置PCB工程/224Q/CH32V305_CH224AQ_20250509_201300/CH32V305_CH224AQ/interface/OledUI/oled_user" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

