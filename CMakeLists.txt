cmake_minimum_required(VERSION 3.20)

project(imxrt1176_blinky LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MCU_FLAGS -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
set(CM4_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
set(LINKER_DIR ${CMAKE_SOURCE_DIR}/linker) # MIMXRT1176.ld includes the other files there

# Every .c/.h under src/ is part of the build. The list is re-scanned at each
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

# ---- Which core is a file built for? ----
# There is one program (.elf) for both cores. Its files are built in three ways:
#
#   M7      the default for what is not listed below: start-up, NXP drivers, emWin
#   either  App and drivers: one copy in flash that both cores can run. It is built for the
#           M4, whose instructions the M7 has too. Its variables are in the shared RAM.
#   M4      the OS files, built a second time, and the files named cm4_*: they run from the M4's RAM
#
# Which core then runs a task is decided in src/Config/SystemConfig.c, not here.
set(SRC ${CMAKE_SOURCE_DIR}/src)

# App and drivers that use NXP drivers or emWin, which are made for the M7.
set(M7_ONLY
    ${SRC}/App/Camera/ ${SRC}/App/Gui/
    ${SRC}/McuDrv/Camera/ ${SRC}/McuDrv/Clock/ ${SRC}/McuDrv/Cm4/ ${SRC}/McuDrv/Display/
    ${SRC}/McuDrv/Nxp/ ${SRC}/McuDrv/Pxp/ ${SRC}/McuDrv/Touch/
)
set(EITHER_CORE_SOURCES
    ${SRC}/Config/SystemConfig.c
    ${SRC}/Os/Os.c
    ${SRC}/Segger/rtt_cores.c
    ${SRC}/Segger/rtt_printf.c
)
set(CM7_SOURCES "")
set(CM4_SOURCES "")
foreach(src IN LISTS APP_SOURCES)
    get_filename_component(name ${src} NAME)
    set(m7_only FALSE)
    foreach(dir IN LISTS M7_ONLY)
        string(FIND ${src} ${dir} pos)
        if(pos EQUAL 0)
            set(m7_only TRUE)
        endif()
    endforeach()

    if(name MATCHES "^cm4_.*\\.c$")
        list(APPEND CM4_SOURCES ${src})
    elseif(src IN_LIST EITHER_CORE_SOURCES)
        # listed above
    elseif(src MATCHES "/src/(App|McuDrv)/.*\\.c$" AND NOT m7_only)
        list(APPEND EITHER_CORE_SOURCES ${src})
    else()
        list(APPEND CM7_SOURCES ${src})
        if(src MATCHES "/src/Os/.*\\.c$")
            list(APPEND CM4_SOURCES ${src})
        endif()
    endif()
endforeach()

# The linker script finds the M4's files and those for either core by these target names.
# The kernel's ARM_CM7 port fits the M4 too: both cores have the same instruction set,
# interrupt controller and single-precision FPU registers. It only masks interrupts for a
# few more cycles, for a fault of early M7 cores.
add_library(for_cm4 OBJECT ${CM4_SOURCES})
add_library(for_either_core OBJECT ${EITHER_CORE_SOURCES})
add_executable(${PROJECT_NAME} ${CM7_SOURCES}
    $<TARGET_OBJECTS:for_cm4> $<TARGET_OBJECTS:for_either_core>)
set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")
target_compile_definitions(${PROJECT_NAME} PRIVATE CORE_CM7)
target_compile_definitions(for_cm4 PRIVATE CORE_CM4)
target_compile_options(${PROJECT_NAME} PRIVATE ${MCU_FLAGS})
target_compile_options(for_cm4 PRIVATE ${CM4_FLAGS})
target_compile_options(for_either_core PRIVATE ${CM4_FLAGS} -mtune=cortex-m7)
set_source_files_properties(${SRC}/Os/FreeRTOS-Kernel/portable/GCC/ARM_CM7/r0p1/port.c
    PROPERTIES COMPILE_DEFINITIONS OS_PORT_ASM_NAMES) # see os_core_names.h

# Per-file build report: one OK / WARNING / ERROR line per .c, then the link result.
set(BUILD_REPORT -DBR_ROOT=${CMAKE_SOURCE_DIR} -P ${CMAKE_SOURCE_DIR}/cmake/build_report.cmake --)
set_target_properties(${PROJECT_NAME} PROPERTIES
    C_LINKER_LAUNCHER   "${CMAKE_COMMAND};-DBR_MODE=link;${BUILD_REPORT}"
)
foreach(target ${PROJECT_NAME} for_cm4 for_either_core)
    set_target_properties(${target} PROPERTIES
        C_COMPILER_LAUNCHER "${CMAKE_COMMAND};-DBR_MODE=compile;${BUILD_REPORT}"
    )
    target_include_directories(${target} PRIVATE ${APP_INCLUDE_DIRS})
    target_compile_options(${target} PRIVATE
        -Wall -Wextra
        -ffunction-sections -fdata-sections
        $<$<CONFIG:Debug>:-Og -g3>
        $<$<CONFIG:Release>:-O2 -g>
    )
endforeach()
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

target_link_options(${PROJECT_NAME} PRIVATE
    ${MCU_FLAGS}
    -L${LINKER_DIR} -T${LINKER_DIR}/MIMXRT1176.ld
    -nostartfiles
    --specs=nano.specs --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${PROJECT_NAME}.map,--cref
    -Wl,--print-memory-usage
)
file(GLOB LINKER_SCRIPTS ${LINKER_DIR}/*.ld)
set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS ${LINKER_SCRIPTS})

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -DNM=${CMAKE_NM} "-DOBJECTS=$<JOIN:$<TARGET_OBJECTS:for_cm4>,@>"
            -P ${CMAKE_SOURCE_DIR}/cmake/check_core_names.cmake
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    VERBATIM
)
