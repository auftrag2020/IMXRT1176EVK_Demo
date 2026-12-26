/* External flash, run in place: the code and constants of the Cortex-M7, and the code for
 * either core (App and drivers). Takes all that the parts before it have not taken. */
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
