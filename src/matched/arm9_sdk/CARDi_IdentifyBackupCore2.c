/*
 * function: CARDi_IdentifyBackupCore2
 * address:  0x020766D8
 * packet:   pkt_020766D8
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Fills the command block's backup spec from a backup type word: total,
 * sector, subsector and page sizes, address width, program, write and erase
 * timings, the initial status byte and the capability bits.  EEPROM, flash
 * and FRAM sizes it knows get their values; any other type clears the type
 * and total size and sets the result to unsupported.  Type 0 (no backup)
 * only clears the spec.
 *
 * Written from the ROM listing.  Notes from matching:
 *  - the capability ORs are two statements where the image has two orr
 *    instructions (0x140 then 0x4200, 0x480 then 0x5000); one folded
 *    constant is split by the encoder into 0x340/0x4000 and 0x1480/0x4000.
 *  - the work sits inside if (type != CARD_BACKUP_TYPE_NOT_USE) and the
 *    unsupported path ends in its own return, so the type 0 path is the
 *    function's exit block.  When the unsupported path is the exit block
 *    (no return, or an early return guard for type 0) the post-colouring
 *    scheduler skips it and the pool load of cardi_common lands one slot
 *    early.
 *  - local names and types (int vender, int device, unsigned long size)
 *    follow the library object's debug info; the types do not change the
 *    bytes.
 *
 * symbols:
 *   MI_CpuFill8                      0x02082BCC  arm
 *   cardi_common                     0x02150200  data
 */

typedef unsigned char u8;
typedef unsigned long u32;

typedef enum CARDBackupType {
    CARD_BACKUP_TYPE_NOT_USE = 0
} CARDBackupType;

/* Fields of a backup type word: device in bits 0-7, log2 of the size in
 * bits 8-15, chip maker in bits 16-23. */
#define BKTYPE_DEVICE(t)  ((t) & 0xFF)
#define BKTYPE_SIZELOG(t) (((t) >> 8) & 0xFF)
#define BKTYPE_MAKER(t)   (((t) >> 16) & 0xFF)

#define BKDEV_EEPROM 1
#define BKDEV_FLASH  2
#define BKDEV_FRAM   3

/* Bits of spec.caps.  BKCAP_ALWAYS is what every type starts with. */
#define BKCAP_ALWAYS        0x203F
#define BKCAP_READ          0x0040
#define BKCAP_WRITE         0x0080
#define BKCAP_PROGRAM       0x0100
#define BKCAP_VERIFY        0x0200
#define BKCAP_ERASE_PAGE    0x0400
#define BKCAP_ERASE_SECTOR  0x0800
#define BKCAP_ERASE_CHIP    0x1000
#define BKCAP_WRITE_STATUS  0x4000
#define BKCAP_ERASE_SUBSECT 0x8000

/* Result code for a type the library cannot drive. */
#define BKRESULT_UNSUPPORTED 3

typedef struct CARDBackupTypeInfo {
    u32 total_size;
    u32 sect_size;
    u32 subsect_size;
    u32 page_size;
    u32 addr_width;
    u32 program_page;
    u32 write_page;
    u32 write_page_total;
    u32 erase_chip;
    u32 erase_chip_total;
    u32 erase_sector;
    u32 erase_sector_total;
    u32 erase_subsector;
    u32 erase_subsector_total;
    u32 erase_page;
    u8 initial_status;
    u8 padding1[3];
    u32 caps;
    u8 padding2[4];
} CARDBackupTypeInfo;

typedef struct CARDiCommandArg {
    int result;
    CARDBackupType type;
    u32 id;
    u32 src;
    u32 dst;
    u32 len;
    CARDBackupTypeInfo spec;
} CARDiCommandArg;

typedef struct CARDiCommon {
    CARDiCommandArg *cmd;
} CARDiCommon;

extern CARDiCommon cardi_common;

void MI_CpuFill8(void *dstp, u8 data, u32 size);

static void CARDi_IdentifyBackupCore2(CARDBackupType type)
{
    CARDiCommandArg *cmd = cardi_common.cmd;

    MI_CpuFill8(&cmd->spec, 0, sizeof(cmd->spec));
    cmd->type = type;
    cmd->spec.caps = BKCAP_ALWAYS;
    if (type != CARD_BACKUP_TYPE_NOT_USE) {
        u32 size = (u32)1 << BKTYPE_SIZELOG(type);
        int device = BKTYPE_DEVICE(type);
        int vender = BKTYPE_MAKER(type);

        cmd->spec.total_size = size;
        cmd->spec.initial_status = 0xFF;
        if (device == BKDEV_EEPROM) {
            switch (size) {
            case 0x200:
                cmd->spec.page_size = 0x10;
                cmd->spec.addr_width = 1;
                cmd->spec.program_page = 5;
                cmd->spec.initial_status = 0xF0;
                break;
            case 0x2000:
                cmd->spec.page_size = 0x20;
                cmd->spec.addr_width = 2;
                cmd->spec.program_page = 5;
                cmd->spec.initial_status = 0x00;
                break;
            case 0x10000:
                cmd->spec.page_size = 0x80;
                cmd->spec.addr_width = 2;
                cmd->spec.program_page = 10;
                cmd->spec.initial_status = 0x00;
                break;
            case 0x20000:
                cmd->spec.page_size = 0x100;
                cmd->spec.addr_width = 3;
                cmd->spec.program_page = 5;
                cmd->spec.initial_status = 0x00;
                break;
            default:
                goto unsupported;
            }
            cmd->spec.sect_size = cmd->spec.page_size;
            cmd->spec.caps |= BKCAP_READ | BKCAP_PROGRAM;
            cmd->spec.caps |= BKCAP_VERIFY | BKCAP_WRITE_STATUS;
            return;
        } else if (device == BKDEV_FLASH) {
            switch (size) {
            case 0x40000:
            case 0x80000:
            case 0x100000:
                cmd->spec.write_page = 25;
                cmd->spec.write_page_total = 300;
                cmd->spec.erase_page = 300;
                cmd->spec.erase_sector = 5000;
                cmd->spec.caps |= BKCAP_WRITE | BKCAP_ERASE_PAGE;
                break;
            case 0x200000:
                cmd->spec.write_page = 23;
                cmd->spec.write_page_total = 300;
                cmd->spec.erase_sector = 500;
                cmd->spec.erase_sector_total = 5000;
                cmd->spec.erase_chip = 10000;
                cmd->spec.erase_chip_total = 60000;
                cmd->spec.initial_status = 0x00;
                cmd->spec.caps |= BKCAP_WRITE | BKCAP_ERASE_PAGE;
                cmd->spec.caps |= BKCAP_ERASE_CHIP | BKCAP_WRITE_STATUS;
                break;
            case 0x400000:
                cmd->spec.erase_sector = 600;
                cmd->spec.erase_sector_total = 3000;
                cmd->spec.erase_subsector = 70;
                cmd->spec.erase_subsector_total = 150;
                cmd->spec.erase_chip = 23000;
                cmd->spec.erase_chip_total = 800000;
                cmd->spec.initial_status = 0x00;
                cmd->spec.subsect_size = 0x1000;
                cmd->spec.caps |= BKCAP_ERASE_CHIP | BKCAP_WRITE_STATUS | BKCAP_ERASE_SUBSECT;
                break;
            case 0x800000:
                if (vender == 0) {
                    cmd->spec.erase_sector = 1000;
                    cmd->spec.erase_sector_total = 3000;
                    cmd->spec.erase_chip = 68000;
                    cmd->spec.erase_chip_total = 160000;
                    cmd->spec.initial_status = 0x00;
                    cmd->spec.caps |= BKCAP_ERASE_CHIP | BKCAP_WRITE_STATUS;
                } else if (vender == 1) {
                    cmd->spec.erase_sector = 1000;
                    cmd->spec.erase_sector_total = 3000;
                    cmd->spec.erase_chip = 68000;
                    cmd->spec.erase_chip_total = 160000;
                    cmd->spec.initial_status = 0x84;
                    cmd->spec.caps |= BKCAP_ERASE_CHIP | BKCAP_WRITE_STATUS;
                }
                break;
            default:
                goto unsupported;
            }
            cmd->spec.sect_size = 0x10000;
            cmd->spec.page_size = 0x100;
            cmd->spec.addr_width = 3;
            cmd->spec.program_page = 5;
            cmd->spec.caps |= BKCAP_READ | BKCAP_PROGRAM | BKCAP_VERIFY | BKCAP_ERASE_SECTOR;
            return;
        } else if (device == BKDEV_FRAM) {
            if (size == 0x2000 || size == 0x8000) {
                cmd->spec.page_size = size;
                cmd->spec.sect_size = size;
                cmd->spec.addr_width = 2;
                cmd->spec.initial_status = 0x00;
                cmd->spec.caps |= BKCAP_READ | BKCAP_PROGRAM;
                cmd->spec.caps |= BKCAP_VERIFY | BKCAP_WRITE_STATUS;
                return;
            }
        }
unsupported:
        cmd->type = CARD_BACKUP_TYPE_NOT_USE;
        cmd->spec.total_size = 0;
        cardi_common.cmd->result = BKRESULT_UNSUPPORTED;
        return;
    }
}
