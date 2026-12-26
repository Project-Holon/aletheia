/*
 * unit:     no
 * function: NNS_G2dSetAnimCtrlCallBackFunctor
 * address:  0x02063000
 * packet:   pkt_02063000
 * region:   arm9
 * compiler: ../2.0/sp2
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 */
#include "../include/Obj00800.h"

void NNS_G2dSetAnimCtrlCallBackFunctor(struct Obj00800 *anim, int p1, int p2, int p3)
{
    anim->f28 = p3;
    anim->f24 = p2;
    anim->f20 = p1;
    anim->f2C = 0;
}
