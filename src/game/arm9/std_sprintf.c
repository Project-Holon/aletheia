/*
 * file:     std_sprintf.c
 * unit:     yes
 * function: string_put_char, string_fill_char, string_put_string, STD_TSPrintf, STD_TSNPrintf, STD_TVSNPrintf
 * address:  0x0208D708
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
 *   _ll_udiv           0x0209C00C  arm
 */
#define va_start(v, l) ((v) = (char *)(((unsigned int)&(l) & ~3u) + 4))
#define va_end(v)
#define __va_size(t) ((sizeof(t) + 3) & ~3)
#define va_arg(ap, t) (*(t *)((ap += __va_size(t)) - __va_size(t)))
struct dst_string_tag {
    unsigned long len;
    char *cur;
    char *base;
};

typedef char *va_list;

typedef unsigned long long u64;

typedef unsigned long u32;

typedef long long s64;

void string_put_char(struct dst_string_tag *p, char c);
void string_fill_char(struct dst_string_tag *p, char c, int n);
void string_put_string(struct dst_string_tag *p, const char *s, int n);
int STD_TSPrintf(char *dst, const char *fmt, ...);
int STD_TSNPrintf(char *dst, int n, const char *fmt, ...);
int STD_TVSNPrintf(char *dst, unsigned long len, const char *fmt, va_list vlist);




void string_put_char(struct dst_string_tag *p, char c)
{
    if (p->len != 0) {
        *p->cur = c;
        p->len--;
    }
    p->cur++;
}



void string_fill_char(struct dst_string_tag *p, char c, int n)
{
    if (n > 0) {
        unsigned long i;
        unsigned long k = p->len;

        if (k > n)
            k = n;
        for (i = 0; i < k; i++)
            p->cur[i] = c;
        p->len -= k;
        p->cur += n;
    }
}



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



int STD_TSPrintf(char *dst, const char *fmt, ...)
{
    int r;
    va_list vlist;
    va_start(vlist, fmt);
    r = STD_TVSNPrintf(dst, 0x7FFFFFFF, fmt, vlist);
    va_end(vlist);
    return r;
}



int STD_TSNPrintf(char *dst, int n, const char *fmt, ...)
{
    int r;
    va_list vlist;
    va_start(vlist, fmt);
    r = STD_TVSNPrintf(dst, n, fmt, vlist);
    va_end(vlist);
    return r;
}



enum {
    flag_blank = 0x001,
    flag_plus = 0x002,
    flag_sharp = 0x004,
    flag_minus = 0x008,
    flag_zero = 0x010,
    flag_l1 = 0x020,
    flag_h1 = 0x040,
    flag_l2 = 0x080,
    flag_h2 = 0x100,
    flag_unsigned = 0x1000
};



int STD_TVSNPrintf(char *dst, unsigned long len, const char *fmt, va_list vlist)
{
    char buf[24];
    int n_buf;
    char prefix[2];
    int n_prefix;
    const char *s = fmt;
    struct dst_string_tag str;
    int flag;
    int width;
    int precision;
    int radix;
    char hex_char;
    const char *p_start;
    int c;
    unsigned long long val;
    int n_pad;

    str.len = len;
    str.cur = str.base = dst;

    while (*s != '\0') {
        /* A Shift-JIS lead byte and the byte after it are one character. */
        if ((unsigned)(((unsigned char)*s ^ 0x20) - 0xA1) < 0x3C) {
            string_put_char(&str, *s++);
            if (*s != '\0')
                string_put_char(&str, *s++);
            continue;
        }
        if (*s != '%') {
            string_put_char(&str, *s++);
            continue;
        }

        flag = 0;
        width = 0;
        p_start = s;
        precision = -1;
        radix = 10;
        hex_char = HEX_LOWER;

        for (;;) {
            switch (*++s) {
            case '+':
                /* Taken as a flag only right after a blank. */
                if (s[-1] != ' ')
                    break;
                flag |= OPT_SIGN;
                continue;
            case ' ':
                flag |= OPT_SPACE;
                continue;
            case '-':
                flag |= OPT_LEFT;
                continue;
            case '0':
                flag |= OPT_ZEROS;
                continue;
            }
            break;
        }

        if (*s == '*') {
            width = va_arg(vlist, int);
            s++;
            if (width < 0) {
                width = -width;
                flag |= OPT_LEFT;
            }
        } else {
            while (*s >= '0' && *s <= '9')
                width = width * 10 + *s++ - '0';
        }

        if (*s == '.') {
            precision = 0;
            if (*++s == '*') {
                precision = va_arg(vlist, int);
                s++;
                if (precision < 0)
                    precision = -1;
            } else {
                while (*s >= '0' && *s <= '9')
                    precision = precision * 10 + *s++ - '0';
            }
        }

        switch (*s) {
        case 'h':
            if (*++s != 'h') {
                flag |= OPT_SHORT;
            } else {
                s++;
                flag |= OPT_CHAR;
            }
            break;
        case 'l':
            if (*++s != 'l') {
                flag |= OPT_LONG;
            } else {
                s++;
                flag |= OPT_LONGLONG;
            }
            break;
        }

        switch (*s) {
        case 'd':
        case 'i':
            break;
        case 'o':
            flag |= OPT_UNSIGNED;
            radix = 8;
            break;
        case 'u':
            flag |= OPT_UNSIGNED;
            break;
        case 'X':
            hex_char = HEX_UPPER;
            goto hex;
        case 'p':
            flag |= OPT_RADIX_PREFIX;
            precision = 8;
            goto hex;
        case 'c':
            if (precision >= 0)
                goto bad;
            c = va_arg(vlist, int);
            if (flag & OPT_LEFT) {
                string_put_char(&str, (char)c);
                string_fill_char(&str, ' ', width - 1);
            } else {
                string_fill_char(&str, (char)((flag & OPT_ZEROS) ? '0' : ' '), width - 1);
                string_put_char(&str, (char)c);
            }
            s++;
            continue;
        case 's': {
            int n_buf;
            char *p_buf;

            p_buf = va_arg(vlist, char *);
            n_buf = 0;

            if (precision < 0) {
                while (p_buf[n_buf] != '\0')
                    n_buf++;
            } else {
                while (n_buf < precision && p_buf[n_buf] != '\0')
                    n_buf++;
            }
            width -= n_buf;
            if (flag & OPT_LEFT) {
                string_put_string(&str, p_buf, n_buf);
                string_fill_char(&str, ' ', width);
            } else {
                string_fill_char(&str, (char)((flag & OPT_ZEROS) ? '0' : ' '), width);
                string_put_string(&str, p_buf, n_buf);
            }
            s++;
            continue;
        }
        case '%':
            if (p_start + 1 != s)
                goto bad;
            string_put_char(&str, *s++);
            continue;
        default:
        bad:
            /* Not a conversion this formatter knows: copy it as text. */
            string_put_string(&str, p_start, s - p_start);
            continue;
        case 'x':
        hex:
            flag |= OPT_UNSIGNED;
            radix = 16;
            break;
        }

        /* Numbers from here on. */
        n_prefix = 0;
        if (flag & OPT_LEFT)
            flag &= ~OPT_ZEROS;
        if (precision >= 0)
            flag &= ~OPT_ZEROS;
        else
            precision = 1;

        if (flag & OPT_UNSIGNED) {
            if (flag & OPT_CHAR)
                val = (unsigned char)va_arg(vlist, int);
            else if (flag & OPT_SHORT)
                val = (unsigned short)va_arg(vlist, int);
            else if (flag & OPT_LONGLONG)
                val = va_arg(vlist, unsigned long long);
            else
                val = va_arg(vlist, unsigned int);
            flag &= ~(OPT_SPACE | OPT_SIGN);
            if (flag & OPT_RADIX_PREFIX) {
                if (radix == 16) {
                    if (val != 0) {
                        prefix[0] = (char)(hex_char + ('x' - HEX_LOWER));
                        prefix[1] = '0';
                        n_prefix = 2;
                    }
                } else if (radix == 8) {
                    prefix[0] = '0';
                    n_prefix = 1;
                }
            }
        } else {
            if (flag & OPT_CHAR)
                val = (signed char)va_arg(vlist, int);
            else if (flag & OPT_SHORT)
                val = (short)va_arg(vlist, int);
            else if (flag & OPT_LONGLONG)
                val = va_arg(vlist, long long);
            else
                val = va_arg(vlist, int);
            if ((val >> 32) & 0x80000000) {
                val = ~val + 1;
                prefix[0] = '-';
                n_prefix = 1;
            } else if (val != 0 || precision != 0) {
                if (flag & OPT_SIGN) {
                    prefix[0] = '+';
                    n_prefix = 1;
                } else if (flag & OPT_SPACE) {
                    prefix[0] = ' ';
                    n_prefix = 1;
                }
            }
        }

        n_buf = 0;
        switch (radix) {
        case 8:
            while (val != 0) {
                int d = (int)(val & 7);
                val >>= 3;
                buf[n_buf++] = (char)(d + '0');
            }
            break;
        case 10:
            if ((val >> 32) == 0) {
                unsigned long v = (unsigned long)val;
                while (v != 0) {
                    unsigned long r = v / 10;
                    int d = (int)(v - r * 10);
                    v = r;
                    buf[n_buf++] = (char)(d + '0');
                }
            } else {
                while (val != 0) {
                    unsigned long long r = val / 10;
                    int d = (int)(val - r * 10);
                    val = r;
                    buf[n_buf++] = (char)(d + '0');
                }
            }
            break;
        case 16:
            while (val != 0) {
                int d = (int)(val & 0xF);
                val >>= 4;
                buf[n_buf++] = (char)(d < 10 ? d + '0' : d + hex_char);
            }
            break;
        }

        /* An octal "0" prefix becomes the leading digit. */
        if (n_prefix > 0 && prefix[0] == '0') {
            buf[n_buf++] = '0';
            n_prefix = 0;
        }

        n_pad = precision - n_buf;
        if (flag & OPT_ZEROS) {
            if (n_pad < width - n_buf - n_prefix)
                n_pad = width - n_buf - n_prefix;
        }
        if (n_pad > 0)
            width -= n_pad;
        width -= n_prefix + n_buf;

        if (!(flag & OPT_LEFT))
            string_fill_char(&str, ' ', width);
        while (n_prefix > 0)
            string_put_char(&str, prefix[--n_prefix]);
        string_fill_char(&str, '0', n_pad);
        while (n_buf > 0)
            string_put_char(&str, buf[--n_buf]);
        if (flag & OPT_LEFT)
            string_fill_char(&str, ' ', width);
        s++;
    }

    if (str.len != 0)
        *str.cur = '\0';
    else if (len != 0)
        str.base[len - 1] = '\0';
    return str.cur - str.base;
}
