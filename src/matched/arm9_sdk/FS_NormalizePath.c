/*
 * function: FS_NormalizePath
 * address:  0x02078078
 * packet:   pkt_02078078
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Splits a path into its archive and a clean relative path. "name:" picks an
 * archive by name, a leading slash means the root of the current archive and
 * anything else starts from the current directory. "." parts are dropped,
 * ".." removes the last name, and both slash kinds become "/". Written from
 * the ROM listing. The archive name scan steps with i = i + 1 + lead; the
 * compound i += form puts the add in another order.
 *
 * symbols:
 *   fsi_archive_state                0x02150B0C  data
 *   current_dir_path                 0x02150C1C  data
 *   fsi_str_slash                    0x020A84A0  data
 *   FSi_CopySafeString               0x02078018  arm
 *   FS_FindArchive                   0x02077EB8  arm
 *   FSi_DecrementSjisPositionToSlash 0x02078834  arm
 *   FSi_TrimSjisTrailingSlash        0x02078868  arm
 */

typedef unsigned long u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int BOOL;

typedef struct FSArchive FSArchive;

typedef struct FSDirPos {
    FSArchive *arc;
    u16 own_id;
    u16 index;
    u32 pos;
} FSDirPos;

typedef struct FSiArchiveBss {
    FSArchive *list;
    FSDirPos current_dir_pos;
} FSiArchiveBss;

extern FSiArchiveBss fsi_archive_state;
extern char current_dir_path[260];
extern const char fsi_str_slash[];

extern int FSi_CopySafeString(char *dst, int dstlen, const char *src, int srclen, BOOL *stickyFailure);
extern FSArchive *FS_FindArchive(const char *name, int name_len);
extern int FSi_DecrementSjisPositionToSlash(const char *str, int pos);
extern int FSi_TrimSjisTrailingSlash(char *str);

/* A path separator: forward or back slash. */
static inline BOOL fs_IsSeparator(u8 c)
{
    return c == '/' || c == '\\';
}

/* First byte of a two-byte Shift-JIS code: 0x81-0x9F or 0xE0-0xFC. */
static inline BOOL fs_IsSjisFirst(u8 c)
{
    return (u32)((c ^ 0x20) - 0xA1) < 0x3C;
}

/* Second byte of a two-byte Shift-JIS code: 0x40-0xFC except 0x7F. */
static inline BOOL fs_IsSjisSecond(char c)
{
    return c != 0x7F && (u8)(c - 0x40) <= 0xBC;
}

static inline BOOL fs_IsSjisPair(const char *s)
{
    return fs_IsSjisFirst((u8)s[0]) && fs_IsSjisSecond(s[1]);
}

FSArchive *FS_NormalizePath(const char *path, u32 *baseid, char *relpath)
{
    FSArchive *arc;
    int pos = 0;
    BOOL failed = 0;

    if (fsi_archive_state.current_dir_pos.arc == 0) {
        fsi_archive_state.current_dir_pos.arc = fsi_archive_state.list;
        fsi_archive_state.current_dir_pos.own_id = 0;
        fsi_archive_state.current_dir_pos.pos = 0;
        fsi_archive_state.current_dir_pos.index = 0;
        current_dir_path[0] = '\0';
    }

    if (fs_IsSeparator((u8)path[0])) {
        /* Absolute path in the current archive. */
        arc = fsi_archive_state.current_dir_pos.arc;
        path++;
        if (baseid) {
            *baseid = 0;
        }
    } else {
        int i;
        for (i = 0;; i = i + 1 + fs_IsSjisFirst((u8)path[i])) {
            u8 c = (u8)path[i];
            if (c == '\0' || fs_IsSeparator(c)) {
                /* Relative path: start from the current directory. */
                arc = fsi_archive_state.current_dir_pos.arc;
                if (baseid) {
                    *baseid = fsi_archive_state.current_dir_pos.own_id;
                }
                if (relpath && fsi_archive_state.current_dir_pos.own_id == 0 && current_dir_path[0] != '\0') {
                    pos += FSi_CopySafeString(relpath, 260, current_dir_path, 260, &failed);
                    pos += FSi_CopySafeString(relpath + pos, 260 - pos, fsi_str_slash, 1, &failed);
                }
                break;
            }
            if (c == ':') {
                /* "name:" picks an archive by name. */
                arc = FS_FindArchive(path, i);
                path += i + 1;
                if (fs_IsSeparator((u8)path[0])) {
                    path++;
                }
                if (baseid) {
                    *baseid = 0;
                }
                break;
            }
        }
    }

    if (relpath) {
        int len = 0;
        while (!failed) {
            char c = path[len];
            if (c != '\0' && !fs_IsSeparator((u8)c)) {
                len += fs_IsSjisPair(&path[len]) ? 2 : 1;
                continue;
            }
            if (len != 0 && !(len == 1 && path[0] == '.')) {
                if (len == 2 && path[0] == '.' && path[1] == '.') {
                    /* ".." drops the last name. */
                    if (pos > 0) {
                        pos--;
                    }
                    pos = FSi_DecrementSjisPositionToSlash(relpath, pos) + 1;
                } else {
                    pos += FSi_CopySafeString(relpath + pos, 260 - pos, path, len, &failed);
                    if (c != '\0') {
                        pos += FSi_CopySafeString(relpath + pos, 260 - pos, fsi_str_slash, 1, &failed);
                    }
                }
            }
            if (c == '\0') {
                break;
            }
            path += len + 1;
            len = 0;
        }
        relpath[pos] = '\0';
        FSi_TrimSjisTrailingSlash(relpath);
    }

    if (failed) {
        arc = 0;
    }
    return arc;
}
