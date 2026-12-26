/* i.MX RT1176, Cortex-M7, code running in place from the QSPI flash (FlexSPI1).
 * The boot ROM expects the flash config block at flash + 0x400 and the image
 * vector table (IVT) at flash + 0x1000. Data lives in DTCM: 256 KB, never cached,
 * so the debugger always sees current values. Only the display's frame buffers
 * (section .sdram) are in the external SDRAM; they are not cleared at start. */

ENTRY(Reset_Handler)

MEMORY
{
    BOOT_CFG (r)  : ORIGIN = 0x30000400, LENGTH = 0xC00
    BOOT_IVT (r)  : ORIGIN = 0x30001000, LENGTH = 0x1000
    FLASH    (rx) : ORIGIN = 0x30002000, LENGTH = 16M - 0x2000
    RAM      (rw) : ORIGIN = 0x20000000, LENGTH = 256K
    SDRAM    (rw) : ORIGIN = 0x80000000, LENGTH = 64M
}

_estack = ORIGIN(RAM) + LENGTH(RAM);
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
