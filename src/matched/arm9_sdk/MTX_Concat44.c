
/*
 * function: MTX_Concat44
 * address:  0x0207BE14
 * packet:   pkt_0207BE14
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * TwlSDK libfx fx_mtx44.o (.comment stamp 4.0.0.1024, dsi/1.1p1).  Body as
 * in the vendor source (sdk/TwlSDK/build/libraries/fx).  The copy-back of the
 * temporary is a plain struct assignment `*ab = tmp`: the compiler's own
 * 64-byte block copy (four ldm!/stm! pairs with both pointers spilled), and
 * the extra register pressure it brings is what spills the b elements early
 * in the rows.
 */

typedef long s32;
typedef long long s64;
typedef s32 fx32;
typedef s64 fx64;

#define FX32_SHIFT 12

typedef union MtxFx44 {
    struct {
        fx32 _00, _01, _02, _03;
        fx32 _10, _11, _12, _13;
        fx32 _20, _21, _22, _23;
        fx32 _30, _31, _32, _33;
    };
    fx32 m[4][4];
    fx32 a[16];
} MtxFx44;

void MTX_Concat44(const MtxFx44 *a, const MtxFx44 *b, MtxFx44 *ab)
{
    MtxFx44 tmp;
    MtxFx44 *p;
    fx32 a0, a1, a2, a3;
    fx32 b0, b1, b2, b3;

    /* Writing into b while still reading it would spoil the result: use tmp then. */
    p = (ab == b) ? &tmp : ab;

    /* Row 0.  Column 2 goes last, so its b values carry over into row 1. */
    a0 = a->_00;
    a1 = a->_01;
    a2 = a->_02;
    a3 = a->_03;
    p->_00 = (fx32)(((fx64)a0 * b->_00 + (fx64)a1 * b->_10 + (fx64)a2 * b->_20 + (fx64)a3 * b->_30) >> FX32_SHIFT);
    p->_01 = (fx32)(((fx64)a0 * b->_01 + (fx64)a1 * b->_11 + (fx64)a2 * b->_21 + (fx64)a3 * b->_31) >> FX32_SHIFT);
    p->_03 = (fx32)(((fx64)a0 * b->_03 + (fx64)a1 * b->_13 + (fx64)a2 * b->_23 + (fx64)a3 * b->_33) >> FX32_SHIFT);

    b0 = b->_02;
    b1 = b->_12;
    b2 = b->_22;
    b3 = b->_32;
    p->_02 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);

    /* Row 1, from column 2 back to column 0, which carries over into row 2. */
    a0 = a->_10;
    a1 = a->_11;
    a2 = a->_12;
    a3 = a->_13;
    p->_12 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);
    p->_11 = (fx32)(((fx64)a0 * b->_01 + (fx64)a1 * b->_11 + (fx64)a2 * b->_21 + (fx64)a3 * b->_31) >> FX32_SHIFT);
    p->_13 = (fx32)(((fx64)a0 * b->_03 + (fx64)a1 * b->_13 + (fx64)a2 * b->_23 + (fx64)a3 * b->_33) >> FX32_SHIFT);

    b0 = b->_00;
    b1 = b->_10;
    b2 = b->_20;
    b3 = b->_30;
    p->_10 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);

    /* Row 2, ending on column 2 again for row 3. */
    a0 = a->_20;
    a1 = a->_21;
    a2 = a->_22;
    a3 = a->_23;
    p->_20 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);
    p->_21 = (fx32)(((fx64)a0 * b->_01 + (fx64)a1 * b->_11 + (fx64)a2 * b->_21 + (fx64)a3 * b->_31) >> FX32_SHIFT);
    p->_23 = (fx32)(((fx64)a0 * b->_03 + (fx64)a1 * b->_13 + (fx64)a2 * b->_23 + (fx64)a3 * b->_33) >> FX32_SHIFT);

    b0 = b->_02;
    b1 = b->_12;
    b2 = b->_22;
    b3 = b->_32;
    p->_22 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);

    /* Row 3. */
    a0 = a->_30;
    a1 = a->_31;
    a2 = a->_32;
    a3 = a->_33;
    p->_32 = (fx32)(((fx64)a0 * b0 + (fx64)a1 * b1 + (fx64)a2 * b2 + (fx64)a3 * b3) >> FX32_SHIFT);
    p->_31 = (fx32)(((fx64)a0 * b->_01 + (fx64)a1 * b->_11 + (fx64)a2 * b->_21 + (fx64)a3 * b->_31) >> FX32_SHIFT);
    p->_30 = (fx32)(((fx64)a0 * b->_00 + (fx64)a1 * b->_10 + (fx64)a2 * b->_20 + (fx64)a3 * b->_30) >> FX32_SHIFT);
    p->_33 = (fx32)(((fx64)a0 * b->_03 + (fx64)a1 * b->_13 + (fx64)a2 * b->_23 + (fx64)a3 * b->_33) >> FX32_SHIFT);

    if (p == &tmp)
        *ab = tmp;
}
