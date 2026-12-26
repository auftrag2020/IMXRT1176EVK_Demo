/* i.MX RT1176, Cortex-M4. The program runs from the M4's own code memory (ITCM), its
 * data is in the M4's DTCM. The addresses are the M4's view; the M7 sees the same memory
 * at 0x20200000 (ITCM) and 0x20220000 (DTCM). The M7 loads the program (Cm4.c). */

ENTRY(Reset_Handler)

MEMORY
{
    ITCM   (rx) : ORIGIN = 0x1FFE0000, LENGTH = 128K
    SHARED (rw) : ORIGIN = 0x20000000, LENGTH = 1K /* Cm4Shared.h; not touched at startup */
    RAM    (rw) : ORIGIN = 0x20000400, LENGTH = 127K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);
_min_stack_size = 0x800;

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > ITCM

    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > ITCM

    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > ITCM

    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > ITCM

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    ._stack_check (NOLOAD) :
    {
        . = ALIGN(8);
        . = . + _min_stack_size;
    } > RAM

    .ARM.attributes 0 : { *(.ARM.attributes) }
}

ASSERT(ADDR(.isr_vector) == ORIGIN(ITCM), "M4 vector table must start at 0x1FFE0000")
