/*
 * function: string_put_char
 * address:  0x0208D708
 * packet:   pkt_0208D708
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Writes one character at the cursor while there is room left, and
 * always moves the cursor by one so the full length is still counted.
 *
 * Written from the ROM listing. Field and local names come from the debug
 * info of the library object.
 */

struct dst_string_tag {
    unsigned long len;
    char *cur;
    char *base;
};

void string_put_char(struct dst_string_tag *p, char c)
{
    if (p->len != 0) {
        *p->cur = c;
        p->len--;
    }
    p->cur++;
}
