/* Puts the finished Cortex-M4 program into the Cortex-M7 image (built for the M7).
 * CM4_IMAGE_BIN is its path, set in CMakeLists.txt. Cm4.c copies it to the M4. */
    .section .rodata.cm4_image, "a"
    .balign 4
    .global g_cm4_image
g_cm4_image:
    .incbin CM4_IMAGE_BIN
    .balign 4
    .global g_cm4_image_end
g_cm4_image_end:
