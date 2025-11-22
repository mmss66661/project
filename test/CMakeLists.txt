cmake_minimum_required(VERSION 3.16)
project(MySTM32Project C CXX ASM)

# 设置交叉编译器
set(CMAKE_C_COMPILER "E:/STM32CubeCLT_1.18.0/GNU-tools-for-STM32/bin/arm-none-eabi-gcc.exe")
set(CMAKE_CXX_COMPILER "E:/STM32CubeCLT_1.18.0/GNU-tools-for-STM32/bin/arm-none-eabi-g++.exe")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_SYSTEM_NAME Generic)

# 添加编译定义
add_compile_definitions(DEBUG STM32F103xB USE_HAL_DRIVER)

# 设置编译标志 - 针对 Cortex-M3
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(
        -g
        -mcpu=cortex-m3           # 改为 cortex-m3
        -mthumb
        # 移除 FPU 相关选项
        # -mfpu=fpv4-sp-d16
        # -mfloat-abi=hard
        -specs=nosys.specs
        -specs=nano.specs
        -ffunction-sections
        -fdata-sections
        -Wall
        -Wextra
        -Wno-unused-parameter
)

# 链接标志 - 针对 Cortex-M3
add_link_options(
        -mcpu=cortex-m3           # 改为 cortex-m3
        -mthumb
        # 移除 FPU 相关选项
        # -mfpu=fpv4-sp-d16
        # -mfloat-abi=hard
        -specs=nosys.specs
        -specs=nano.specs
        -Wl,--gc-sections
        -Wl,-Map=${PROJECT_NAME}.map
        -u _printf_float          # 如果需要浮点格式化支持
        -u _scanf_float           # 如果需要浮点扫描支持
)

# 添加源文件
add_executable(${PROJECT_NAME}
        src/main.c
        # 添加其他源文件...
)

# 设置目标属性
set_target_properties(${PROJECT_NAME} PROPERTIES
        SUFFIX ".elf"
)

# 链接器脚本
target_link_options(${PROJECT_NAME} PRIVATE
        -T${CMAKE_SOURCE_DIR}/STM32F103C8Tx_FLASH.ld
)