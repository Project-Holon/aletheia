/*
 * file:     gt2auth.c
 * unit:     yes
 * function: gti2VerifyChallenge, gti2GetChallenge, gti2GetResponse, gti2CheckResponse
 * address:  0x02194AD8
 * region:   ov009
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   current_time  0x0217F264  arm  ov009
 *   srand         0x020946C8  arm
 *   rand          0x02094694  arm
 *   strlen                   0x0209477C  arm
 *   gti2VerifyChallenge      0x02194AD8  arm  ov009
 *   _s32_div_f               0x0209C0A4  arm
 *   abs                      0x02091588  arm
 *   gGt2AuthChallengeKey               0x021A591C  data
 */
#define CALCULATEODDMODE(buffer, i, oddmode) ((buffer[i-1] & 1) ^ (i & 1) ^ oddmode ^ (buffer[0] & 1) ^ ((buffer[0] < 79) ? 1 : 0) ^ ((buffer[i-1] < buffer[0]) ? 1 : 0))
#include "gsplatformutil.h"
extern void srand(unsigned int seed);
#ifdef __MWERKS__
#define rand randHeader
#endif
#include "../arm9/msl_stdlib.h"
#ifdef __MWERKS__
/* original prototypes: the DS code declares these with other argument or return types than the definitions */
#undef rand
extern int rand();
#endif
#include "../arm9/msl_string_str.h"
extern int gti2VerifyChallenge();
#include "../arm9/msl_crt.h"
int gti2VerifyChallenge(unsigned char *buffer);
unsigned char *gti2GetChallenge(unsigned char *buffer);
unsigned char *gti2GetResponse(unsigned char *buffer, unsigned char *challenge);
int gti2CheckResponse(unsigned char *p, unsigned char *q);
extern char gGt2AuthChallengeKey[];

/*
 * sdk:      gti2VerifyChallenge (gt2auth.o)
 *
 * The two comparisons are written as `? 1 : 0` conditional expressions (w6_nm);
 * as plain comparisons the last two eor operands come out swapped.
 */
int gti2VerifyChallenge(unsigned char *buffer)
{
    int oddmode;
    int i;

    oddmode = 0;
    for (i = 1; i < 32; i++) {
        oddmode = (buffer[i - 1] & 1) ^ (i & 1) ^ oddmode ^ (buffer[0] & 1) ^ ((buffer[0] < 79) ? 1 : 0) ^ ((buffer[i - 1] < buffer[0]) ? 1 : 0);
        if ((oddmode && !(buffer[i] & 1)) || (!oddmode && (buffer[i] & 1) == 1))
            return 0;
    }
    return 1;
}


/*
 * sdk:      gti2GetChallenge (gt2auth.o)
 *
 * Fills a 32-byte GT2 challenge: one PRNG seed (the current time), 33 + rand() % 93 per byte and
 * the odd/even parity fix-up driven by the vendor CALCULATEODDMODE macro.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/ov_sdk/gti2GetChallenge.c  *       --func gti2GetChallenge --addr 0x02194B74 --region ov009 --arm --cc 1.1p1 --lang c99
 */
unsigned char *gti2GetChallenge(unsigned char *buffer)
{
	int i;
	int oddmode;

	srand(current_time());
	buffer[0] = (unsigned char)(33 + rand() % 93);

	oddmode = 0;
	for (i = 1; i < 32; i++)
	{
		oddmode = CALCULATEODDMODE(buffer, i, oddmode);
		buffer[i] = (unsigned char)(33 + rand() % 93);

		if ((oddmode && (buffer[i] & 1) == 0) || (!oddmode && ((buffer[i] & 1) == 1)))
			buffer[i]++;
	}
	return buffer;
}


/*
 * sdk:      gti2GetResponse (libdwcgsgt2.TWL.HYB.a(gt2auth.o))
 */
unsigned char *gti2GetResponse(unsigned char *buffer, unsigned char *challenge)
{
    int i;
    int valid;
    char cchar;
    int keylen;
    int chalrand;

    keylen = strlen(gGt2AuthChallengeKey);
    valid = gti2VerifyChallenge(challenge);
    for (i = 0; i < 32; i++)
    {
        if (!valid || i == 0 || i == 13)
        {
            chalrand = rand();
            buffer[i] = (unsigned char)(33 + chalrand % 93);
        }
        else
        {
            if (i == 1 || i == 14)
                cchar = challenge[i];
            else
                cchar = challenge[i - 1];
            chalrand = gGt2AuthChallengeKey[(i + challenge[i]) % keylen];
            buffer[i] = (unsigned char)(33 + abs(challenge[(i * challenge[i] + chalrand) % 32] ^ gGt2AuthChallengeKey[(cchar * (i * 17991)) % keylen]) % 93);
        }
    }
    return buffer;
}

/*
 * Compares 0x20 bytes, skipping the first and the 0xdth: 0 at the first
 * difference, 1 when the rest agree.
 */
int gti2CheckResponse(unsigned char *p, unsigned char *q)
{
    int i;

    for (i = 0; i < 0x20; i++) {
        if (i != 0 && i != 0xd && p[i] != q[i]) return 0;
    }
    return 1;
}
