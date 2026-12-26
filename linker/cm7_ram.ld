/* Cortex-M7: its variables (in its DTCM) and its main stack. cm7_startup.c loads them. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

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

._stack_check (NOLOAD) :
{
    . = ALIGN(8);
    . = . + _min_stack_size;
} > RAM
