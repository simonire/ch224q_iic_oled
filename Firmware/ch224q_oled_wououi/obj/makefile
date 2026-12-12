################################################################################
# MRS Version: 3.1.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf
FLAGS_C :=  -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/debug" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/peripheral/inc" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/User" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/key" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/pd_induce" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI/oled_phy" -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/interface/WouoUI" -std=gnu99
FLAGS_C_FILE := .compile_c_flags

FLAGS_CPP :=  -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -std=gnu++11 -fabi-version=0
FLAGS_CPP_FILE := .compile_cpp_flags

FLAGS_ASM :=  -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -x assembler-with-cpp -I"d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board"
FLAGS_ASM_FILE := .compile_asm_flags

FLAGS_LD:=  -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -T "d:\Studio\高速数据屏幕总线\61-Github\ch224q_iic_oled\Firmware\ch224q_oled_wououi\board\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"ch224q_oled.map" --specs=nano.specs -u _printf_float --specs=nosys.specs
FLAGS_LD_FILE := .ld_flags

$(FLAGS_C_FILE): FORCE
	@echo '$(FLAGS_C)' | cmp -s - $@ || echo '$(FLAGS_C)' > $@
$(FLAGS_CPP_FILE): FORCE
	@echo '$(FLAGS_CPP)' | cmp -s - $@ || echo '$(FLAGS_CPP)' > $@
$(FLAGS_ASM_FILE): FORCE
	@echo '$(FLAGS_ASM)' | cmp -s - $@ || echo '$(FLAGS_ASM)' > $@
$(FLAGS_LD_FILE): FORCE
	@echo '$(FLAGS_LD)' | cmp -s - $@ || echo '$(FLAGS_LD)' > $@
.PHONY: FORCE
FORCE:

# All of the sources participating in the build are defined here
-include sources.mk
-include interface/pd_induce/subdir.mk
-include interface/WouoUI/oled_phy/subdir.mk
-include interface/WouoUI/subdir.mk
-include board/peripheral/src/subdir.mk
-include board/debug/subdir.mk
-include board/subdir.mk
-include User/subdir.mk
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

SOURCES_LIST := .sources_list
$(SOURCES_LIST): FORCE
	@echo '$(C_SRCS) $(CPP_SRCS) $(S_UPPER_SRCS)' | tr ' ' '\n' | sort > $@.tmp
	@cmp -s $@.tmp $@ || mv $@.tmp $@
	@rm -f $@.tmp

LD_SCRIPTS := d:/Studio/高速数据屏幕总线/61-Github/ch224q_iic_oled/Firmware/ch224q_oled_wououi/board/Link.ld

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
ch224q_oled.hex \

SECONDARY_LIST += \
ch224q_oled.lst \

SECONDARY_SIZE += \
ch224q_oled.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: ch224q_oled.elf secondary-outputs

# Tool invocations
ch224q_oled.elf: $(OBJS) $(USER_OBJS_ESCAPE) $(SOURCES_LIST) $(FLAGS_LD_FILE) $(LD_SCRIPTS)
	@	riscv-none-embed-gcc -march=rv32imacxw -mabi=ilp32 -msmall-data-limit=8 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -T "d:\Studio\高速数据屏幕总线\61-Github\ch224q_iic_oled\Firmware\ch224q_oled_wououi\board\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"ch224q_oled.map" --specs=nano.specs -u _printf_float --specs=nosys.specs -o "ch224q_oled.elf" $(OBJS) $(LIBS)
ch224q_oled.hex: ch224q_oled.elf
	@	riscv-none-embed-objcopy -O ihex "ch224q_oled.elf" "ch224q_oled.hex"
ch224q_oled.lst: ch224q_oled.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "ch224q_oled.elf" > "ch224q_oled.lst"
ch224q_oled.siz: ch224q_oled.elf
	riscv-none-embed-size --format=berkeley "ch224q_oled.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) ch224q_oled.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
	-$(RM) $(FLAGS_C_FILE) $(FLAGS_CPP_FILE) $(FLAGS_ASM_FILE) $(FLAGS_LD_FILE) $(SOURCES_LIST)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets