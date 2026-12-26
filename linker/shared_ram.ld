/* RAM for both cores: the variables of App and drivers, whose code can run on either core
 * (files of the CMake target for_either_core). cm7_startup.c loads them. */
.shared_data : ALIGN(4)
{
    _shared_data_start = .;
    *for_either_core.dir*(.data*)
    . = ALIGN(4);
    _shared_data_end = .;
} > SHARED AT > FLASH
_shared_load = LOADADDR(.shared_data);

.shared_bss (NOLOAD) : ALIGN(4)
{
    _shared_bss_start = .;
    *for_either_core.dir*(.bss* COMMON)
    . = ALIGN(4);
    _shared_bss_end = .;
} > SHARED
