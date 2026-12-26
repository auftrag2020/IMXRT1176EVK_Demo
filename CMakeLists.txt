cmake_minimum_required(VERSION 3.20)

project(imxrt1176_blinky LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MCU_FLAGS -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker/MIMXRT1176_cm7.ld)
set(CM4_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
set(CM4_LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/linker/MIMXRT1176_cm4.ld)

# Every .c/.h under src/ is part of the build. (The second core's program is further down.) The list is re-scanned at each
# configure; scripts/build.sh configures before every build, so adding or
# moving files needs no edit here. (No CONFIGURE_DEPENDS: with Ninja it adds a
# glob-check step that is counted in the [n/N] progress but never shown.)
file(GLOB_RECURSE APP_SOURCES
    ${CMAKE_SOURCE_DIR}/src/*.c
    ${CMAKE_SOURCE_DIR}/src/*.h
)

# Every folder that holds a header is an include path, and only those: headers
# are always included by bare name (#include "Led.h"), never with a folder.
# Third-party headers (NXP drivers, emWin) go in as system headers: no warnings.
set(NXP_DIR ${CMAKE_SOURCE_DIR}/src/McuDrv/Nxp)
set(EMWIN_DIR ${CMAKE_SOURCE_DIR}/src/Segger/emWin)
set(APP_INCLUDE_DIRS "")
set(VENDOR_INCLUDE_DIRS "")
foreach(src IN LISTS APP_SOURCES)
    if(src MATCHES "\\.h$")
        get_filename_component(dir ${src} DIRECTORY)
        string(FIND "${dir}/" "${NXP_DIR}/" is_nxp)
        string(FIND "${dir}/" "${EMWIN_DIR}/" is_emwin)
        if(is_nxp EQUAL 0 OR is_emwin EQUAL 0)
            list(APPEND VENDOR_INCLUDE_DIRS ${dir})
        else()
            list(APPEND APP_INCLUDE_DIRS ${dir})
        endif()
    endif()
endforeach()
list(REMOVE_DUPLICATES APP_INCLUDE_DIRS)
list(REMOVE_DUPLICATES VENDOR_INCLUDE_DIRS)

# Enforce that rule (and unique header names); fails the configure, and so the
# build, with file:line of each offending #include. Third-party code is exempt.
include(${CMAKE_SOURCE_DIR}/cmake/include_rules.cmake)
check_include_rules(
    FILES   ${APP_SOURCES}
    EXCLUDE ${CMAKE_SOURCE_DIR}/src/Os/FreeRTOS-Kernel ${NXP_DIR} ${EMWIN_DIR}
)

# The FreeRTOS kernel (src/Os/FreeRTOS-Kernel, V11.3.3) is picked up by the glob
# above like any other module: its core .c files, the GCC ARM_CM7 port, and the
# include/ and port folders as include paths. Only the CM7 port and no
# portable/MemMang/heap_x.c are kept in the tree (static allocation only), so
# don't copy other ports or heaps into src/ or they will be compiled too.

add_executable(${PROJECT_NAME} ${APP_SOURCES})
set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")

# Per-file build report: one OK / WARNING / ERROR line per .c, then the link result.
set(BUILD_REPORT -DBR_ROOT=${CMAKE_SOURCE_DIR} -P ${CMAKE_SOURCE_DIR}/cmake/build_report.cmake --)
set_target_properties(${PROJECT_NAME} PROPERTIES
    C_COMPILER_LAUNCHER "${CMAKE_COMMAND};-DBR_MODE=compile;${BUILD_REPORT}"
    C_LINKER_LAUNCHER   "${CMAKE_COMMAND};-DBR_MODE=link;${BUILD_REPORT}"
)
target_include_directories(${PROJECT_NAME} PRIVATE ${APP_INCLUDE_DIRS})
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE ${VENDOR_INCLUDE_DIRS})

# Settings of the NXP drivers: chip, code in flash, SDRAM set up by the boot ROM (dcd.c).
target_compile_definitions(${PROJECT_NAME} PRIVATE
    CPU_MIMXRT1176DVMAA_cm7
    XIP_EXTERNAL_FLASH=1
    XIP_BOOT_HEADER_ENABLE=1
    XIP_BOOT_HEADER_DCD_ENABLE=1
)

# NXP's own .c files are not ours to fix: no warnings from them.
set(NXP_SOURCES ${APP_SOURCES})
list(FILTER NXP_SOURCES INCLUDE REGEX "/src/McuDrv/Nxp/.*\\.c$")
set_source_files_properties(${NXP_SOURCES} PROPERTIES COMPILE_OPTIONS "-w")

# emWin comes as a library only (built by NXP for the Cortex-M7, hard-float ABI).
target_link_libraries(${PROJECT_NAME} PRIVATE ${EMWIN_DIR}/lib/libemWin_M7.a)

target_compile_options(${PROJECT_NAME} PRIVATE
    ${MCU_FLAGS}
    -Wall -Wextra
    -ffunction-sections -fdata-sections
    $<$<CONFIG:Debug>:-Og -g3>
    $<$<CONFIG:Release>:-O2 -g>
)

target_link_options(${PROJECT_NAME} PRIVATE
    ${MCU_FLAGS}
    -T${LINKER_SCRIPT}
    -nostartfiles
    --specs=nano.specs --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${PROJECT_NAME}.map,--cref
    -Wl,--print-memory-usage
)
set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS ${LINKER_SCRIPT})

# ---- The program of the second core, the Cortex-M4 (src_cm4/) ----
# Linked on its own, then put into the firmware above as data: the M7 copies it into the
# M4's memory and starts the M4 (src/McuDrv/Cm4/Cm4.c). So there is still one .hex to flash.
# It has its own FreeRTOS, built from the same kernel sources with src_cm4/FreeRTOSConfig.h.
# The kernel's ARM_CM7 port fits the M4 too: both cores have the same instruction set,
# interrupt controller and single-precision FPU registers. It only masks interrupts for a
# few more cycles, for a fault of early M7 cores.
set(CM4_DIR ${CMAKE_SOURCE_DIR}/src_cm4)
set(KERNEL_DIR ${CMAKE_SOURCE_DIR}/src/Os/FreeRTOS-Kernel)
set(KERNEL_PORT_DIR ${KERNEL_DIR}/portable/GCC/ARM_CM7/r0p1)
file(GLOB_RECURSE CM4_SOURCES ${CM4_DIR}/*.c ${CM4_DIR}/*.h)
check_include_rules(FILES ${CM4_SOURCES})

add_executable(cm4 ${CM4_SOURCES}
    ${CMAKE_SOURCE_DIR}/src/App/Led/Led.c
    ${CMAKE_SOURCE_DIR}/src/McuDrv/Gpio/Gpio.c
    ${KERNEL_DIR}/list.c
    ${KERNEL_DIR}/queue.c
    ${KERNEL_DIR}/tasks.c
    ${KERNEL_PORT_DIR}/port.c
)
set_target_properties(cm4 PROPERTIES
    SUFFIX ".elf"
    C_COMPILER_LAUNCHER "${CMAKE_COMMAND};-DBR_MODE=compile;${BUILD_REPORT}"
    C_LINKER_LAUNCHER   "${CMAKE_COMMAND};-DBR_MODE=link;${BUILD_REPORT}"
    LINK_DEPENDS ${CM4_LINKER_SCRIPT}
)
target_include_directories(cm4 PRIVATE
    ${CM4_DIR}
    ${CMAKE_SOURCE_DIR}/src/App/Led
    ${CMAKE_SOURCE_DIR}/src/McuDrv/Cm4
    ${CMAKE_SOURCE_DIR}/src/McuDrv/Gpio
    ${KERNEL_DIR}/include
    ${KERNEL_PORT_DIR}
)
target_compile_options(cm4 PRIVATE
    ${CM4_FLAGS}
    -Wall -Wextra
    -ffunction-sections -fdata-sections
    $<$<CONFIG:Debug>:-Og -g3>
    $<$<CONFIG:Release>:-O2 -g>
)
target_link_options(cm4 PRIVATE
    ${CM4_FLAGS}
    -T${CM4_LINKER_SCRIPT}
    -nostartfiles
    --specs=nano.specs --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=cm4.map,--cref
    -Wl,--print-memory-usage
)

set(CM4_BIN ${CMAKE_BINARY_DIR}/cm4.bin)
add_custom_command(OUTPUT ${CM4_BIN}
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:cm4> ${CM4_BIN}
    DEPENDS cm4
    COMMENT "Creating cm4.bin"
    VERBATIM
)
target_sources(${PROJECT_NAME} PRIVATE ${CM4_DIR}/cm4_image.S)
set_source_files_properties(${CM4_DIR}/cm4_image.S PROPERTIES
    COMPILE_DEFINITIONS "CM4_IMAGE_BIN=\"${CM4_BIN}\""
    OBJECT_DEPENDS ${CM4_BIN}
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    VERBATIM
)
