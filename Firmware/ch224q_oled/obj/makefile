################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include interface/pd_induce/subdir.mk
-include interface/OledUI/oled_user/subdir.mk
-include interface/OledUI/oled_prot/subdir.mk
-include interface/OledUI/oled_phy/subdir.mk
-include board/peripheral/src/subdir.mk
-include board/debug/subdir.mk
-include board/subdir.mk
-include User/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
CH32V305_CH224AQ.hex \

SECONDARY_LIST += \
CH32V305_CH224AQ.lst \

SECONDARY_SIZE += \
CH32V305_CH224AQ.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: CH32V305_CH224AQ.elf secondary-outputs

# Tool invocations
CH32V305_CH224AQ.elf: $(OBJS) $(USER_OBJS_ESCAPE)
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -T "d:\Studio\高速数据屏幕总线\5-外置PCB工程\224Q\CH32V305_CH224AQ_20250509_201300\CH32V305_CH224AQ\board\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"CH32V305_CH224AQ.map" --specs=nano.specs -u _printf_float --specs=nosys.specs -o "CH32V305_CH224AQ.elf" $(OBJS) $(LIBS)
CH32V305_CH224AQ.hex: CH32V305_CH224AQ.elf
	@	riscv-none-embed-objcopy -O ihex "CH32V305_CH224AQ.elf" "CH32V305_CH224AQ.hex"
CH32V305_CH224AQ.lst: CH32V305_CH224AQ.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "CH32V305_CH224AQ.elf" > "CH32V305_CH224AQ.lst"
CH32V305_CH224AQ.siz: CH32V305_CH224AQ.elf
	riscv-none-embed-size --format=berkeley "CH32V305_CH224AQ.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) CH32V305_CH224AQ.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets