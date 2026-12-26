/* What the i.MX RT1176 boot ROM reads from the QSPI flash before it starts us:
 * the FlexSPI flash configuration block (FCB), the image vector table (IVT) and,
 * through it, NXP's device configuration data (DCD, dcd.c), which sets up the SDRAM.
 *
 * The FCB has the values of NXP's EVK demos: 4-bit read (command 0xEB) at 133 MHz.
 * They fit the flash chip of the EVK, not the one of the newer EVKB. */
#include <stddef.h>
#include <stdint.h>

extern void cm7_Reset_Handler(void);
extern const uint8_t dcd_data[]; /* dcd.c */

#define FLASH_BASE 0x30000000u
#define FLASH_SIZE (16u * 1024u * 1024u) /* the EVK's size; the EVKB has more */

/* One LUT word = two instructions: opcode[15:10], pads[9:8] (0 = 1 pad, 2 = 4 pads),
 * operand[7:0]. */
#define LUT(op0, arg0, op1, arg1) \
    (((uint32_t)(op0) << 10) | (arg0) | ((uint32_t)(op1) << 26) | ((uint32_t)(arg1) << 16))
#define PADS4(arg) ((2u << 8) | (arg))
#define OP_CMD   0x01u
#define OP_ADDR  0x02u
#define OP_DUMMY 0x0Cu
#define OP_WRITE 0x08u
#define OP_READ  0x09u
#define OP_STOP  0x00u

typedef struct {
    uint32_t tag;
    uint32_t version;
    uint32_t reserved0;
    uint8_t read_sample_clk;  /* 1 = loopback from the DQS pad */
    uint8_t cs_hold_time;
    uint8_t cs_setup_time;
    uint8_t column_addr_width;
    uint32_t config_cmds[12]; /* 0x010..0x03F, all 0: send no setup commands */
    uint32_t controller_misc;
    uint8_t device_type;      /* 1 = serial NOR */
    uint8_t pad_type;         /* 4 = four data lines */
    uint8_t serial_clk;       /* 7 = 133 MHz */
    uint8_t lut_custom_seq;
    uint32_t reserved1[2];
    uint32_t size_a1;
    uint32_t size_other[3];
    uint32_t pad_overrides[4];
    uint32_t timing[4];       /* 0x070..0x07F, all 0: ROM defaults */
    uint32_t lut[64];
    uint32_t lut_custom[12];
    uint32_t reserved2[4];
    uint32_t page_size;
    uint32_t sector_size;
    uint8_t ip_cmd_clk;       /* 1 = 30 MHz */
    uint8_t uniform_block;
    uint8_t reserved3[2];
    uint32_t reserved4;
    uint32_t block_size;
    uint32_t reserved5[11];
} FlashConfig;

_Static_assert(offsetof(FlashConfig, controller_misc) == 0x040, "FCB layout");
_Static_assert(offsetof(FlashConfig, size_a1) == 0x050, "FCB layout");
_Static_assert(offsetof(FlashConfig, lut) == 0x080, "FCB layout");
_Static_assert(offsetof(FlashConfig, page_size) == 0x1C0, "FCB layout");
_Static_assert(sizeof(FlashConfig) == 0x200, "FCB layout");

__attribute__((section(".boot_cfg"), used))
const FlashConfig g_flash_config = {
    .tag = 0x42464346u,     /* "FCFB" */
    .version = 0x56010400u, /* V1.4.0 */
    .read_sample_clk = 1u,
    .cs_hold_time = 3u,
    .cs_setup_time = 3u,
    .controller_misc = 0x10u, /* safe configuration */
    .device_type = 1u,
    .pad_type = 4u,
    .serial_clk = 7u,
    .size_a1 = FLASH_SIZE,
    .lut = {
        [4 * 0]      = LUT(OP_CMD, 0xEB, OP_ADDR, PADS4(24)), /* quad read */
        [4 * 0 + 1]  = LUT(OP_DUMMY, PADS4(6), OP_READ, PADS4(4)),
        [4 * 1]      = LUT(OP_CMD, 0x05, OP_READ, 4),      /* read status */
        [4 * 3]      = LUT(OP_CMD, 0x06, OP_STOP, 0),      /* write enable */
        [4 * 5]      = LUT(OP_CMD, 0x20, OP_ADDR, 24),     /* erase 4 KB sector */
        [4 * 8]      = LUT(OP_CMD, 0xD8, OP_ADDR, 24),     /* erase 64 KB block */
        [4 * 9]      = LUT(OP_CMD, 0x02, OP_ADDR, 24),     /* program page */
        [4 * 9 + 1]  = LUT(OP_WRITE, 4, OP_STOP, 0),
        [4 * 11]     = LUT(OP_CMD, 0x60, OP_STOP, 0),      /* erase chip */
    },
    .page_size = 256u,
    .sector_size = 4u * 1024u,
    .ip_cmd_clk = 1u,
    .block_size = 64u * 1024u,
};

typedef struct {
    uint32_t start;
    uint32_t size;
    uint32_t plugin;
    uint32_t reserved;
} BootData;

typedef struct {
    uint32_t header; /* tag 0xD1, length 32 (big endian), version 4.1 */
    void (*entry)(void);
    uint32_t reserved1;
    const void *dcd;
    const BootData *boot_data;
    const void *self;
    const void *csf;
    uint32_t reserved2;
} Ivt;

typedef struct {
    Ivt ivt;
    BootData boot_data;
} BootIvt;

__attribute__((section(".boot_ivt"), used))
const BootIvt g_boot_ivt = {
    .ivt = {
        .header = 0x412000D1u,
        .entry = cm7_Reset_Handler,
        .dcd = dcd_data,
        .boot_data = &g_boot_ivt.boot_data,
        .self = &g_boot_ivt.ivt,
    },
    .boot_data = { .start = FLASH_BASE, .size = FLASH_SIZE, .reserved = 0xFFFFFFFFu },
};
