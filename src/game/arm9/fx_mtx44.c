/*
 * file:     fx_mtx44.c
 * unit:     yes
 * function: func_0207BDB4, MTX_Copy44To43_, func_0207BE14, MTX_FrustumW, MTX_PerspectiveW, MTX_OrthoW
 * address:  0x0207BDB4
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   FX_InvAsync                    0x0207C8A0  arm
 *   FX_GetDivResultFx64c           0x0207C848  arm
 *   _ll_sdiv                       0x0209BE5C  arm
 *   FX_Div                         0x0207C768  arm
 *   FX_GetDivResult                0x0207C86C  arm
 */
typedef long fx32_0207BDB4;

typedef union {
    fx32_0207BDB4 m[4][4];
    fx32_0207BDB4 a[16];
} MtxFx44_0207BDB4;

typedef long fx32_0207BDE0;

typedef union {
    fx32_0207BDE0 m[4][4];
    fx32_0207BDE0 a[16];
} MtxFx44_0207BDE0;

typedef union {
    fx32_0207BDE0 m[4][3];
    fx32_0207BDE0 a[12];
} MtxFx43;

typedef long s32;

typedef long long s64;

typedef s32 fx32_2;

typedef s64 fx64_0207BDB4;

typedef union MtxFx44_2 {
    struct {
        fx32_2 _00, _01, _02, _03;
        fx32_2 _10, _11, _12, _13;
        fx32_2 _20, _21, _22, _23;
        fx32_2 _30, _31, _32, _33;
    };
    fx32_2 m[4][4];
    fx32_2 a[16];
} MtxFx44_2;

typedef long fx32;

typedef long long fx64;

typedef long long fx64c;

typedef unsigned long u32;

typedef unsigned long long u64;

typedef volatile u64 vu64;

typedef union {
    struct {
        fx32 _00, _01, _02, _03;
        fx32 _10, _11, _12, _13;
        fx32 _20, _21, _22, _23;
        fx32 _30, _31, _32, _33;
    };
    fx32 m[4][4];
    fx32 a[16];
} MtxFx44;

void FX_InvAsync(fx32 denom);
fx64c FX_GetDivResultFx64c(void);
fx32 FX_Div(fx32 numer, fx32 denom);
fx32 FX_GetDivResult(void);
asm void func_0207BDB4(MtxFx44_0207BDB4 *pDst);
asm void MTX_Copy44To43_(MtxFx44_0207BDE0 *pSrc, MtxFx43 *pDst);
void MTX_Concat44(const MtxFx44_2 *a, const MtxFx44_2 *b, MtxFx44_2 *ab);
void MTX_FrustumW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx);
void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx);
void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx);

/*
 * sdk:      MTX_Identity44_ (fx_mtx44.o)
 *
 * asm:      fixed-register stm block (stmia r0!, {r1, r2, r3} runs) has no C spelling
 */
asm void func_0207BDB4(MtxFx44_0207BDB4 *pDst)
{
    mov r2, #0x1000
    mov r3, #0
    stmia r0!, {r2, r3}
    mov r1, #0
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r1, r2}
    bx lr
}

/*
 * sdk:      MTX_Copy44To43_ (fx_mtx44.o)
 *
 * asm:      fixed-register ldm/stm block copy (ldmia r0!/stmia r1!, {r2, r3, r12}) has no C spelling
 */
asm void MTX_Copy44To43_(MtxFx44_0207BDE0 *pSrc, MtxFx43 *pDst)
{
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #4
    stmia r1!, {r2, r3, r12}
    bx lr
}

#define FX32_SHIFT 12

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

#define FX32_ONE 4096

#define REG_DIV_NUMER (*(u64 *)0x04000290)

#define REG_DIV_DENOM (*(u64 *)0x04000298)

static inline void FX_InvAsyncImm(fx32 denom)
{
    REG_DIV_NUMER = (fx64)FX32_ONE << 32;
    REG_DIV_DENOM = (u32)denom;
}

static inline fx32 FX_Mul(fx32 v1, fx32 v2)
{
    return (fx32)(((fx64)v1 * v2 + 0x800LL) >> 12);
}

static inline fx32 FX_Mul32x64c(fx32 v32, fx64c v64c)
{
    return (fx32)((v64c * v32 + 0x80000000LL) >> 32);
}

void MTX_FrustumW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx)
{
    fx64c inv1;
    fx64c inv2;
    fx32 dblN;

    FX_InvAsync(r - l);

    mtx->_01 = 0;
    mtx->_02 = 0;
    mtx->_03 = 0;
    mtx->_10 = 0;
    mtx->_12 = 0;
    mtx->_13 = 0;
    mtx->_23 = -scaleW;
    mtx->_30 = 0;
    mtx->_31 = 0;
    mtx->_33 = 0;

    dblN = n << 1;

    inv1 = FX_GetDivResultFx64c();
    FX_InvAsyncImm(t - b);
    if (scaleW != FX32_ONE) {
        inv1 = (inv1 * scaleW) / FX32_ONE;
    }
    mtx->_00 = FX_Mul32x64c(dblN, inv1);

    inv2 = FX_GetDivResultFx64c();
    FX_InvAsyncImm(n - f);
    if (scaleW != FX32_ONE) {
        inv2 = (inv2 * scaleW) / FX32_ONE;
    }
    mtx->_11 = FX_Mul32x64c(dblN, inv2);
    mtx->_20 = FX_Mul32x64c(r + l, inv1);
    mtx->_21 = FX_Mul32x64c(t + b, inv2);

    inv1 = FX_GetDivResultFx64c();
    if (scaleW != FX32_ONE) {
        inv1 = (inv1 * scaleW) / FX32_ONE;
    }
    mtx->_22 = FX_Mul32x64c(f + n, inv1);
    mtx->_32 = FX_Mul32x64c(FX_Mul(dblN, f), inv1);
}

static inline void FX_DivAsyncImm(fx32 numer, fx32 denom)
{
    REG_DIV_NUMER = (fx64)numer << 32;
    REG_DIV_DENOM = (u32)denom;
}

void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx)
{
    fx32 one_tan;
    fx64c t;

    one_tan = FX_Div(fovyCos, fovySin);
    FX_InvAsyncImm(n - f);
    if (scaleW != FX32_ONE) {
        one_tan = (one_tan * scaleW) / FX32_ONE;
    }

    mtx->_01 = 0;
    mtx->_02 = 0;
    mtx->_03 = 0;
    mtx->_10 = 0;
    mtx->_11 = one_tan;
    mtx->_12 = 0;
    mtx->_13 = 0;
    mtx->_20 = 0;
    mtx->_21 = 0;
    mtx->_23 = -scaleW;
    mtx->_30 = 0;
    mtx->_31 = 0;
    mtx->_33 = 0;

    t = FX_GetDivResultFx64c();
    FX_DivAsyncImm(one_tan, aspect);
    if (scaleW != FX32_ONE) {
        t = (t * scaleW) / FX32_ONE;
    }
    mtx->_22 = FX_Mul32x64c(f + n, t);
    mtx->_32 = FX_Mul32x64c(FX_Mul(n << 1, f), t);

    mtx->_00 = FX_GetDivResult();
}

void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44 *mtx)
{
    fx64c inv1;
    fx64c inv2;
    fx64c inv3;

    FX_InvAsync(r - l);

    mtx->_01 = 0;
    mtx->_02 = 0;
    mtx->_03 = 0;
    mtx->_10 = 0;
    mtx->_12 = 0;
    mtx->_13 = 0;
    mtx->_20 = 0;
    mtx->_21 = 0;
    mtx->_23 = 0;
    mtx->_33 = scaleW;

    inv1 = FX_GetDivResultFx64c();
    FX_InvAsyncImm(t - b);
    if (scaleW != FX32_ONE) {
        inv1 = (inv1 * scaleW) / FX32_ONE;
    }
    mtx->_00 = FX_Mul32x64c(FX32_ONE * 2, inv1);

    inv2 = FX_GetDivResultFx64c();
    FX_InvAsyncImm(n - f);
    if (scaleW != FX32_ONE) {
        inv2 = (inv2 * scaleW) / FX32_ONE;
    }
    mtx->_11 = FX_Mul32x64c(FX32_ONE * 2, inv2);

    inv3 = FX_GetDivResultFx64c();
    if (scaleW != FX32_ONE) {
        inv3 = (inv3 * scaleW) / FX32_ONE;
    }
    mtx->_22 = FX_Mul32x64c(FX32_ONE * 2, inv3);
    mtx->_30 = FX_Mul32x64c(-(r + l), inv1);
    mtx->_31 = FX_Mul32x64c(-(t + b), inv2);
    mtx->_32 = FX_Mul32x64c(f + n, inv3);
}
