/*
 * function: func_01FF836C
 * address:  0x01FF836C
 * packet:   itcm
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 * symbols:
 *   func_01FF82A8    0x01FF82A8  thumb
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

extern BOOL func_01FF82A8(const u8 *src, u32 len, const void *digest);

void func_01FF836C(void)
{
    u8 *header = (u8 *)OS_TWL_HEADER_ADDR;
    BOOL result = 1;

    if (header[0x1C] & 1) {
        Segment *table[4];
        const void *compareDigests[4];
        int i;

        table[0] = (Segment *)(header + 0x28);
        table[1] = (Segment *)(header + 0x38);
        table[2] = (Segment *)(header + 0x1C8);
        table[3] = (Segment *)(header + 0x1D8);
        compareDigests[0] = header + 0x3A0;
        compareDigests[1] = header + 0x314;
        compareDigests[2] = header + 0x350;
        compareDigests[3] = header + 0x364;

        for (i = 0; i < 4; i++) {
            u32 address = table[i]->address;
            u32 size = table[i]->size;
            if (i == 0) {
                /* the first segment's first 0x4000 bytes are not covered */
                address += 0x4000;
                size -= 0x4000;
            }
            result &= OSi_VerifyStaticSegmentHash((const u8 *)address, size, compareDigests[i]);
        }
    }

    while (result == 0) {
    }
}
