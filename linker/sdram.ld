/* External SDRAM: the frame buffers of display and camera. Not cleared at start. */
.sdram (NOLOAD) : { *(.sdram*) } > SDRAM
