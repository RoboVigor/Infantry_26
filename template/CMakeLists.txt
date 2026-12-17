cmake_minimum_required(VERSION 3.24)
project(RVCornerStone LANGUAGES C ASM)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(cmake/sources.cmake)
add_executable(infantry ${FIRMWARE_SOURCES}
    platform/gcc/startup_stm32f427xx.S platform/gcc/syscalls.c)
set_target_properties(infantry PROPERTIES SUFFIX .elf)
target_include_directories(infantry PRIVATE ${FIRMWARE_INCLUDE_DIRS})
# Do not emulate ARMCC's compiler-defined macros in GCC.
target_compile_definitions(infantry PRIVATE STM32F427_437xx USE_STDPERIPH_DRIVER ARM_MATH_CM4 ROBOT_LOOP_ONE USE_USB_OTG_FS)
set(CPU_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
target_compile_options(infantry PRIVATE ${CPU_FLAGS}
    -ffunction-sections -fdata-sections
    $<$<CONFIG:Debug>:-O0;-g3>
    $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-include;${CMAKE_CURRENT_SOURCE_DIR}/platform/gcc/compat.h>)
target_link_options(infantry PRIVATE ${CPU_FLAGS}
    -T${CMAKE_CURRENT_SOURCE_DIR}/platform/gcc/stm32f427ii.ld
    -nostartfiles --specs=nano.specs
    -Wl,--gc-sections -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/infantry.map
    -Wl,--print-memory-usage)
set_property(TARGET infantry APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/platform/gcc/stm32f427ii.ld")
target_link_libraries(infantry PRIVATE m c)
add_custom_command(TARGET infantry POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:infantry> ${CMAKE_CURRENT_BINARY_DIR}/infantry.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:infantry> ${CMAKE_CURRENT_BINARY_DIR}/infantry.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:infantry>
    BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/infantry.hex ${CMAKE_CURRENT_BINARY_DIR}/infantry.bin
    VERBATIM)
find_program(OPENOCD openocd)
if(OPENOCD)
    add_custom_target(flash
        COMMAND ${OPENOCD} -f ${CMAKE_CURRENT_SOURCE_DIR}/debug/openocd.cfg
            -c "program {$<TARGET_FILE:infantry>} verify reset exit"
        DEPENDS infantry USES_TERMINAL VERBATIM)
endif()
