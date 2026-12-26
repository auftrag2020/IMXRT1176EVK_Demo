/* i.MX RT1176, one program for both cores. The parts are in this folder:
 *
 *   memory_map.ld   all memories: address, size, which core
 *   flash_boot.ld   external flash: boot data and vector table at fixed addresses
 *   cm4_ram.ld      Cortex-M4: start-up, OS and stack
 *   shared_ram.ld   variables of App and drivers, for both cores
 *   flash_code.ld   external flash: code that runs in place
 *   cm7_ram.ld      Cortex-M7: variables and stack
 *   sdram.ld        external SDRAM: frame buffers
 *
 * Keep the order: a file's code goes to the first part that asks for it, and flash_code.ld and
 * cm7_ram.ld take all that is left. None of the RAM is cached, so the debugger always sees
 * current values. */

ENTRY(cm7_Reset_Handler)

INCLUDE memory_map.ld

SECTIONS
{
    INCLUDE flash_boot.ld
    INCLUDE cm4_ram.ld
    INCLUDE shared_ram.ld
    INCLUDE flash_code.ld
    INCLUDE cm7_ram.ld
    INCLUDE sdram.ld

    .ARM.attributes 0 : { *(.ARM.attributes) }
}
