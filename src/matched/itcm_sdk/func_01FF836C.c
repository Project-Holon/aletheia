/*
 * function: OSi_VerifyStaticSegments
 * address:  0x01FF836C
 * packet:   pkt_01FF836C
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 * sdk:      OSi_VerifyStaticSegments
 *
 * When bit 0 of byte 0x1C of the TWL ROM header copy (0x02FFE000) is set, it
 * checks four static segments against their HMAC-SHA1 digests in the header
 * through OSi_VerifyStaticSegmentHash: the segments whose address/size pairs
 * sit at header +0x28, +0x38, +0x1C8 and +0x1D8, against the digests at
 * +0x3A0, +0x314, +0x350 and +0x364. The first segment skips its first 0x4000
 * bytes. If any check fails it spins forever.
 *
 * Written from the ROM listing. The library's debug info names the locals
 * result, header, compareDigests, table, i, size and address, and an 8-byte struct
 * Segment with address at +0 and size at +4 (the ldm {r0, r1} loads the pair).
 * Declaring table before compareDigests puts it at sp+0x10 above the digests
 * at sp+0, as in the image; the final spin is a loop that tests result == 0.
 *
 * symbols:
 *   OSi_VerifyStaticSegmentHash    0x01FF82A8  thumb
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

extern BOOL OSi_VerifyStaticSegmentHash(const u8 *src, u32 len, const void *digest);

/* the TWL ROM header copy in main memory */
#define OS_TWL_HEADER_ADDR  0x02FFE000

typedef struct Segment {
    u32 address;
    u32 size;
} Segment;

void OSi_VerifyStaticSegments(void)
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
