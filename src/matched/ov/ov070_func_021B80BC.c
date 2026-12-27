/*
 * function: ITEMMENU_RefreshPocketSortActor
 * address:  0x021B80BC
 * packet:   pkt_ov070_021B80BC
 * region:   ov070
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Tail call to ITEMMENU_UpdatePocketSortActor.
 *
 * symbols:
 *   ITEMMENU_UpdatePocketSortActor  0x021BB5A4  thumb  ov070
 */

void ITEMMENU_RefreshPocketSortActor(void *p)
{
    void ITEMMENU_UpdatePocketSortActor(char *p);
    ITEMMENU_UpdatePocketSortActor(p);
}
