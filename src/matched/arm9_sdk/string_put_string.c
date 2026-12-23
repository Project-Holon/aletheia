/*
 * function: string_put_string
 * address:  0x0208D788
 * packet:   pkt_0208D788
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Copies n characters of s to the cursor, as many as fit in the room
 * left, and moves the cursor by n. Does nothing when n is 0 or less.
 *
 * Written from the ROM listing. Field and local names come from the debug
 * info of the library object.
 */

struct dst_string_tag {
    unsigned long len;
    char *cur;
    char *base;
};

void string_put_string(struct dst_string_tag *p, const char *s, int n)
{
    if (n > 0) {
        unsigned long i;
        unsigned long k = p->len;

        if (k > n)
            k = n;
        for (i = 0; i < k; i++)
            p->cur[i] = s[i];
        p->len -= k;
        p->cur += n;
    }
}
