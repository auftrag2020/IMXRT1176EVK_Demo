/* i.MX RT1176, one program for both cores. Every address below means the same memory on both,
 * so each function and variable has one address and one name. Only the
 * M7 has its DTCM at 0x20000000 (the M4 has other memory there, unused), and only the M4
 * its ITCM at 0x1FFE0000, so code for either core uses neither.
 *
 *   Cortex-M7: code runs in place from the QSPI flash (FlexSPI1), data in its DTCM.
 *   Cortex-M4: its OS and start-up run from its RAM; the M7 copies them there (Cm4.c).
 *   Either:    App and drivers, one copy in the flash, variables in the shared RAM.
 * The files of the last two are found by their CMake target, for_cm4 and for_either_core.
 *
 * The boot ROM expects the flash config block at flash + 0x400 and the image
 * vector table (IVT) at flash + 0x1000. None of the RAM is cached, so the debugger always
 * sees current values. The display's frame buffers (section .sdram) are in the external
 * SDRAM; they are not cleared at start. */

ENTRY(cm7_Reset_Handler)

MEMORY
{
    BOOT_CFG (r)  : ORIGIN = 0x30000400, LENGTH = 0xC00
    BOOT_IVT (r)  : ORIGIN = 0x30001000, LENGTH = 0x1000
    FLASH    (rx) : ORIGIN = 0x30002000, LENGTH = 16M - 0x2000
    RAM      (rw) : ORIGIN = 0x20000000, LENGTH = 256K
    CM4_CODE (rx) : ORIGIN = 0x1FFE0000, LENGTH = 128K /* the M4's ITCM; only the M4 uses this address */
    CM4_RAM  (rw) : ORIGIN = 0x20240000, LENGTH = 128K /* on-chip RAM (OCRAM1) */
    SHARED   (rw) : ORIGIN = 0x20260000, LENGTH = 128K /* on-chip RAM (OCRAM1) */
    SDRAM    (rw) : ORIGIN = 0x80000000, LENGTH = 64M
}

_estack = ORIGIN(RAM) + LENGTH(RAM);
_cm4_estack = ORIGIN(CM4_RAM) + LENGTH(CM4_RAM);
_min_stack_size = 0x800;

SECTIONS
{
    .boot_cfg : { KEEP(*(.boot_cfg)) } > BOOT_CFG
    .boot_ivt : { KEEP(*(.boot_ivt)) KEEP(*(.boot_hdr.dcd_data)) } > BOOT_IVT

    /* 234 vectors: the table must be aligned to 1024 bytes. */
    .isr_vector : ALIGN(1024)
    {
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* ---- Cortex-M4 ---- */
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

    /* ---- Variables of code for either core ---- */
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

    /* ---- Cortex-M7, and code for either core ---- */
    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > FLASH

    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    .sdram (NOLOAD) : { *(.sdram*) } > SDRAM

    ._stack_check (NOLOAD) :
    {
        . = ALIGN(8);
        . = . + _min_stack_size;
    } > RAM

    .ARM.attributes 0 : { *(.ARM.attributes) }
}

ASSERT(ADDR(.isr_vector) == ORIGIN(FLASH), "vector table must start at 0x30002000")
ASSERT(ADDR(.cm4_code) == ORIGIN(CM4_CODE), "M4 vector table must start at 0x1FFE0000")
