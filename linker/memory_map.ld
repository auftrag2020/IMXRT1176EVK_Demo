/* All memories, and which core uses them. An address means the same memory on both cores,
 * so each function and variable has one address and one name. The two exceptions are private:
 * only the M7 has RAM at 0x20000000, only the M4 has CM4_CODE at 0x1FFE0000. */
MEMORY
{
    /* External QSPI flash (FlexSPI1) */
    BOOT_CFG (r)  : ORIGIN = 0x30000400, LENGTH = 0xC00
    BOOT_IVT (r)  : ORIGIN = 0x30001000, LENGTH = 0x1000
    FLASH    (rx) : ORIGIN = 0x30002000, LENGTH = 16M - 0x2000

    /* Cortex-M7: its DTCM */
    RAM      (rw) : ORIGIN = 0x20000000, LENGTH = 256K

    /* Cortex-M4: its ITCM, and on-chip RAM (OCRAM1) */
    CM4_CODE (rx) : ORIGIN = 0x1FFE0000, LENGTH = 128K
    CM4_RAM  (rw) : ORIGIN = 0x20240000, LENGTH = 128K

    /* Both cores: on-chip RAM (OCRAM1) */
    SHARED   (rw) : ORIGIN = 0x20260000, LENGTH = 128K

    /* External SDRAM */
    SDRAM    (rw) : ORIGIN = 0x80000000, LENGTH = 64M
}

_min_stack_size = 0x800; /* at least this much must stay free for the main stack of each core */
