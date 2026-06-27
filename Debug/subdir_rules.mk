################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"D:/New folder/change_voltage/sdk/services/sm_sys_voltage" -I"D:/New folder/change_voltage/Debug" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage" -I"C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_10_00_04/source" -I"D:/New folder/change_voltage/sdk/sm_utils/algorithms" -I"D:/New folder/gpio_toggle_output_hiz/sm_utils/algorithms" -I"D:/New folder/change_voltage/sdk/services/sm_vol_ctrl" -I"D:/New folder/change_voltage/sdk/bsp" -I"D:/New folder/change_voltage/sdk/sm_utils/timing" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/src" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/inc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/cfg" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage/sdk/services/sm_batter_current" -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1529533110: ../change_voltage.syscfg
	@echo 'SysConfig - building file: "$<"'
	"C:/ti/ccs2100/ccs/utils/sysconfig_1.28.0/sysconfig_cli.bat" -s "C:/ti/mspm0_sdk_2_10_00_04/.metadata/product.json" --script "D:/New folder/change_voltage/change_voltage.syscfg" -o "." --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.cmd: build-1529533110 ../change_voltage.syscfg
device.opt: build-1529533110
device.cmd.genlibs: build-1529533110
ti_msp_dl_config.c: build-1529533110
ti_msp_dl_config.h: build-1529533110
Event.dot: build-1529533110

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"D:/New folder/change_voltage/sdk/services/sm_sys_voltage" -I"D:/New folder/change_voltage/Debug" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage" -I"C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_10_00_04/source" -I"D:/New folder/change_voltage/sdk/sm_utils/algorithms" -I"D:/New folder/gpio_toggle_output_hiz/sm_utils/algorithms" -I"D:/New folder/change_voltage/sdk/services/sm_vol_ctrl" -I"D:/New folder/change_voltage/sdk/bsp" -I"D:/New folder/change_voltage/sdk/sm_utils/timing" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/src" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/inc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/cfg" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage/sdk/services/sm_batter_current" -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g310x_ticlang.o: C:/ti/mspm0_sdk_2_10_00_04/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0g310x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"D:/New folder/change_voltage/sdk/services/sm_sys_voltage" -I"D:/New folder/change_voltage/Debug" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage" -I"C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_10_00_04/source" -I"D:/New folder/change_voltage/sdk/sm_utils/algorithms" -I"D:/New folder/gpio_toggle_output_hiz/sm_utils/algorithms" -I"D:/New folder/change_voltage/sdk/services/sm_vol_ctrl" -I"D:/New folder/change_voltage/sdk/bsp" -I"D:/New folder/change_voltage/sdk/sm_utils/timing" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/src" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/inc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc/cfg" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est/soc" -I"D:/New folder/change_voltage/sdk/services/sm_soc_est" -I"D:/New folder/change_voltage/sdk/sm_utils" -I"D:/New folder/change_voltage/sdk/services/sm_batter_current" -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


