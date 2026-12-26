/* External flash, fixed addresses: what the boot ROM reads (flash config block at flash + 0x400,
 * image vector table at flash + 0x1000), then the vector table of the Cortex-M7. */
.boot_cfg : { KEEP(*(.boot_cfg)) } > BOOT_CFG
.boot_ivt : { KEEP(*(.boot_ivt)) KEEP(*(.boot_hdr.dcd_data)) } > BOOT_IVT

/* 234 vectors: the table must be aligned to 1024 bytes. */
.isr_vector : ALIGN(1024)
{
    KEEP(*(.isr_vector))
    . = ALIGN(4);
} > FLASH
ASSERT(ADDR(.isr_vector) == ORIGIN(FLASH), "vector table must start at 0x30002000")
