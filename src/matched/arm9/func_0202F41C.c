/*
 * unit:     no
 * function: SAVE_EVENT_SetOriginalTrainer
 * address:  0x0202F41C
 * packet:   pkt_0202EF98
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * symbols:
 *   POKE_TOOL_SetBoxValue  0x02017E64  thumb
 *   STRBUF_Delete  0x02045808  arm
 */

int SAVE_EVENT_SetOriginalTrainer(int a0, int a1, int a2){ int t0 = func_02008510((int)((a1 + 0) + 0), (int)(a2 + 0)); int t1 = func_02008530((int)((a1 + 0) + 0)); int t2 = func_02008550((int)((a1 + 0) + 0)); int t3 = POKE_TOOL_SetBoxValue((int)((a0 + 0) + 0), (int)0x8d, (int)((t0 + 0) + 0)); int t4 = POKE_TOOL_SetBoxValue((int)((a0 + 0) + 0), (int)0x9a, (int)((t2 + 0) + 0)); int t5 = POKE_TOOL_SetBoxValue((int)((a0 + 0) + 0), (int)7, (int)((t1 + 0) + 0)); int t6 = STRBUF_Delete((int)((t0 + 0) + 0)); return t6; }
