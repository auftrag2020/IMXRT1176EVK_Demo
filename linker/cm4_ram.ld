/* Cortex-M4: vector table, start-up and OS (files of the CMake target for_cm4). Stored in the
 * flash; the M7 copies code and data to the addresses here before it starts the M4 (Cm4.c). */
_cm4_estack = ORIGIN(CM4_RAM) + LENGTH(CM4_RAM);

.cm4_code : ALIGN(1024)
{
    _cm4_code_start = .;
    KEEP(*(.cm4_vectors))
    *for_cm4.dir*(.text* .rodata*)
    . = ALIGN(4);
    _cm4_code_end = .;
} > CM4_CODE AT > FLASH
_cm4_code_load = LOADADDR(.cm4_code);

.cm4_data : ALIGN(4)
{
    _cm4_data_start = .;
    *for_cm4.dir*(.data*)
    . = ALIGN(4);
    _cm4_data_end = .;
} > CM4_RAM AT > FLASH
_cm4_data_load = LOADADDR(.cm4_data);

.cm4_bss (NOLOAD) : ALIGN(8)
{
    _cm4_bss_start = .;
    *for_cm4.dir*(.bss* COMMON)
    . = ALIGN(4);
    _cm4_bss_end = .;
} > CM4_RAM

._cm4_stack_check (NOLOAD) :
{
    . = ALIGN(8);
    . = . + _min_stack_size;
} > CM4_RAM
ASSERT(ADDR(.cm4_code) == ORIGIN(CM4_CODE), "M4 vector table must start at 0x1FFE0000")
