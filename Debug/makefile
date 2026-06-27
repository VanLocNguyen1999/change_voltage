################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

CG_TOOL_ROOT := C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS

GEN_OPTS__FLAG := @"./device.opt" 
GEN_CMDS__FLAG := -Wl,-l"./device_linker.cmd" 

ORDERED_OBJS += \
"./change_voltage.o" \
"./ti_msp_dl_config.o" \
"./startup_mspm0g310x_ticlang.o" \
"./sdk/bsp/sm_bsp.o" \
"./sdk/services/sm_batter_current/sm_batter_current.o" \
"./sdk/services/sm_can_if/sm_can_if.o" \
"./sdk/services/sm_soc_est/sm_soc_est.o" \
"./sdk/services/sm_soc_est/soc/cfg/LFP_40130FS.o" \
"./sdk/services/sm_soc_est/soc/cfg/NMC_21700_48X.o" \
"./sdk/services/sm_soc_est/soc/soc_data.o" \
"./sdk/services/sm_soc_est/soc/src/battery_model.o" \
"./sdk/services/sm_soc_est/soc/src/soc_estimator.o" \
"./sdk/services/sm_sys_voltage/sm_sys_voltage.o" \
"./sdk/services/sm_vol_ctrl/sm_vol_ctrl.o" \
"./sdk/sm_utils/algorithms/sm_lowpass_filter.o" \
"./sdk/sm_utils/sm_math.o" \
$(GEN_CMDS__FLAG) \
-Wl,-ldevice.cmd.genlibs \
-Wl,-llibc.a \

-include ../makefile.init

RM := DEL /F
RMDIR := RMDIR /S/Q

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir_vars.mk
-include sdk/bsp/subdir_vars.mk
-include sdk/services/sm_batter_current/subdir_vars.mk
-include sdk/services/sm_can_if/subdir_vars.mk
-include sdk/services/sm_soc_est/subdir_vars.mk
-include sdk/services/sm_soc_est/soc/cfg/subdir_vars.mk
-include sdk/services/sm_soc_est/soc/subdir_vars.mk
-include sdk/services/sm_soc_est/soc/src/subdir_vars.mk
-include sdk/services/sm_sys_voltage/subdir_vars.mk
-include sdk/services/sm_vol_ctrl/subdir_vars.mk
-include sdk/sm_utils/algorithms/subdir_vars.mk
-include sdk/sm_utils/subdir_vars.mk
-include subdir_rules.mk
-include sdk/bsp/subdir_rules.mk
-include sdk/services/sm_batter_current/subdir_rules.mk
-include sdk/services/sm_can_if/subdir_rules.mk
-include sdk/services/sm_soc_est/subdir_rules.mk
-include sdk/services/sm_soc_est/soc/cfg/subdir_rules.mk
-include sdk/services/sm_soc_est/soc/subdir_rules.mk
-include sdk/services/sm_soc_est/soc/src/subdir_rules.mk
-include sdk/services/sm_sys_voltage/subdir_rules.mk
-include sdk/services/sm_vol_ctrl/subdir_rules.mk
-include sdk/sm_utils/algorithms/subdir_rules.mk
-include sdk/sm_utils/subdir_rules.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C55_DEPS)),)
-include $(C55_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(S67_DEPS)),)
-include $(S67_DEPS)
endif
ifneq ($(strip $(S62_DEPS)),)
-include $(S62_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(OPT_DEPS)),)
-include $(OPT_DEPS)
endif
ifneq ($(strip $(C??_DEPS)),)
-include $(C??_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(S??_DEPS)),)
-include $(S??_DEPS)
endif
ifneq ($(strip $(C64_DEPS)),)
-include $(C64_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(S64_DEPS)),)
-include $(S64_DEPS)
endif
ifneq ($(strip $(CLA_DEPS)),)
-include $(CLA_DEPS)
endif
ifneq ($(strip $(S55_DEPS)),)
-include $(S55_DEPS)
endif
ifneq ($(strip $(SV7A_DEPS)),)
-include $(SV7A_DEPS)
endif
ifneq ($(strip $(C62_DEPS)),)
-include $(C62_DEPS)
endif
ifneq ($(strip $(C67_DEPS)),)
-include $(C67_DEPS)
endif
ifneq ($(strip $(K_DEPS)),)
-include $(K_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(C43_DEPS)),)
-include $(C43_DEPS)
endif
ifneq ($(strip $(S43_DEPS)),)
-include $(S43_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(SA_DEPS)),)
-include $(SA_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
EXE_OUTPUTS += \
change_voltage.out 

EXE_OUTPUTS__QUOTED += \
"change_voltage.out" 


# All Target
all: $(OBJS) $(GEN_CMDS)
	@$(MAKE) --no-print-directory -Onone "change_voltage.out"

# Tool invocations
change_voltage.out: $(OBJS) $(GEN_CMDS)
	@echo 'Arm Linker - building target: "$@"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -gdwarf-3 -Wall -Wl,-m"change_voltage.map" -Wl,-i"C:/ti/mspm0_sdk_2_10_00_04/source" -Wl,-i"D:/New folder/change_voltage" -Wl,-i"D:/New folder/change_voltage/Debug/syscfg" -Wl,-i"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/lib" -Wl,--diag_wrap=off -Wl,--display_error_number -Wl,--warn_sections -Wl,--xml_link_info="change_voltage_linkInfo.xml" -Wl,--rom_model -o "change_voltage.out" $(ORDERED_OBJS)
	@echo 'Finished building target: "$@"'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(GEN_MISC_FILES__QUOTED)$(GEN_FILES__QUOTED)$(EXE_OUTPUTS__QUOTED)
	-$(RM) "change_voltage.o" "ti_msp_dl_config.o" "startup_mspm0g310x_ticlang.o" "sdk\bsp\sm_bsp.o" "sdk\services\sm_batter_current\sm_batter_current.o" "sdk\services\sm_can_if\sm_can_if.o" "sdk\services\sm_soc_est\sm_soc_est.o" "sdk\services\sm_soc_est\soc\cfg\LFP_40130FS.o" "sdk\services\sm_soc_est\soc\cfg\NMC_21700_48X.o" "sdk\services\sm_soc_est\soc\soc_data.o" "sdk\services\sm_soc_est\soc\src\battery_model.o" "sdk\services\sm_soc_est\soc\src\soc_estimator.o" "sdk\services\sm_sys_voltage\sm_sys_voltage.o" "sdk\services\sm_vol_ctrl\sm_vol_ctrl.o" "sdk\sm_utils\algorithms\sm_lowpass_filter.o" "sdk\sm_utils\sm_math.o" 
	-$(RM) "change_voltage.d" "ti_msp_dl_config.d" "startup_mspm0g310x_ticlang.d" "sdk\bsp\sm_bsp.d" "sdk\services\sm_batter_current\sm_batter_current.d" "sdk\services\sm_can_if\sm_can_if.d" "sdk\services\sm_soc_est\sm_soc_est.d" "sdk\services\sm_soc_est\soc\cfg\LFP_40130FS.d" "sdk\services\sm_soc_est\soc\cfg\NMC_21700_48X.d" "sdk\services\sm_soc_est\soc\soc_data.d" "sdk\services\sm_soc_est\soc\src\battery_model.d" "sdk\services\sm_soc_est\soc\src\soc_estimator.d" "sdk\services\sm_sys_voltage\sm_sys_voltage.d" "sdk\services\sm_vol_ctrl\sm_vol_ctrl.d" "sdk\sm_utils\algorithms\sm_lowpass_filter.d" "sdk\sm_utils\sm_math.d" 
	-@echo ' '

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets

