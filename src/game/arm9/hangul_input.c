/*
 * file:     hangul_input.c
 * unit:     yes
 * function: HANGUL_IsSyllable, HANGUL_GetFinalIndex, JOSA_Select, JOSA_SelectForDecoWord, HANGUL_IsHangul, HANGUL_IsJamo, HANGUL_IsConsonant, HANGUL_IsVowel, HANGUL_GetInitialIndex, HANGUL_GetVowelIndex, HANGUL_GetFinalIndexOfConsonant, HANGUL_CombineVowels, HANGUL_CombineFinals, HANGUL_Decompose, HANGUL_Compose, HANGUL_ComposeFromConsonantVowel, HANGUL_AddFinal, HANGUL_Create, HANGUL_SetFont, HANGUL_Delete, HANGUL_Input, HANGUL_Backspace, HANGUL_Flush, HANGUL_Clear, HANGUL_HasChar, HANGUL_GetChar, HANGUL_GetLength, HANGUL_Push, HANGUL_ComposeStep
 * address:  0x0202FC10
 * cartridge: ko
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Only the Korean cartridges have this file (`cartridge: ko`), so `address:` is
 * the black_ko address.  English Black has nothing between app_power.c and rc4.c.
 * The name is the file name string that HANGUL_Create passes to the
 * allocator.
 *
 * The first part picks the Korean particle (josa) that follows a word.  The
 * second part composes Hangul syllables from the jamo that name entry types.
 *
 * symbols:
 *   GFL_HEAP_Alloc  0x02030734  arm
 *   GFL_HEAP_Free   0x020307B0  arm
 *   GF_FONT_HasGlyph  0x0201DB34  thumb ko
 *   _s32_div_f      0x0209C0A4  arm
 */
#include "../types.h"
#include "../version.h"
#include "hangul_input.h"

#if LANGUAGE == LANGUAGE_KOREAN

#include "gf_font.h"
#include "gfl_heap_wrap.h"

/* Unicode: the precomposed syllables and the compatibility jamo. */
#define HANGUL_SYLLABLE_FIRST  0xAC00
#define HANGUL_SYLLABLE_END    0xD7A4
#define HANGUL_CONSONANT_FIRST 0x3131
#define HANGUL_VOWEL_FIRST     0x314F
#define HANGUL_JAMO_END        0x3164

#define HANGUL_VOWEL_COUNT 21
#define HANGUL_FINAL_COUNT 28   /* with "no final" as 0 */

#define HANGUL_SYLLABLE(initial, vowel, final) \
    (((initial) * HANGUL_VOWEL_COUNT + (vowel)) * HANGUL_FINAL_COUNT + HANGUL_SYLLABLE_FIRST + (final))

#define HANGUL_FINAL_RIEUL 8

/* The particle code of a word tag: the low bits select the particle pair. */
#define JOSA_TYPE_MASK 0xF
#define JOSA_TYPE_RO   5       /* "euro" or "ro": a final rieul counts as no final */
#define JOSA_TYPE_COUNT 8

/* For each digit 0 to 9, one bit: its Korean reading ends in a consonant. */
#define JOSA_DIGITS_CLOSED    0x1CB
#define JOSA_DIGITS_CLOSED_RO 0x49  /* without the digits that end in rieul */

/* One bit for each word marker value: the marker is read with a final consonant. */
#define JOSA_MARKERS_CLOSED 0x200

#define HANGUL_COMPOSER_STEPS 6

struct HangulComposer {
    struct GfFont *font;
    u16 chars[HANGUL_COMPOSER_STEPS];  /* the composed character after each step */
    u16 keys[HANGUL_COMPOSER_STEPS];   /* the jamo typed at each step */
    u16 count;
};

extern const u16 josa_ko_020A0AB8[2][JOSA_TYPE_COUNT]; /* [ends in a consonant][type] */
extern s8 combine_ko_020A7E80[7][3];    /* vowel, vowel, compound vowel */
extern s8 final_ko_020A7E95[];          /* final index of each consonant jamo, -1 if none */
extern s8 initial_ko_020A7EB3[];        /* initial index of each consonant jamo, -1 if none */
extern s8 combine_ko_020A7ED1[11][3];   /* final, initial, compound final */
extern char str_ko_020A7EF4[];          /* "hangul_input.c" */


u32 HANGUL_IsSyllable(u16 ch)
{
    if (ch >= HANGUL_SYLLABLE_FIRST && ch < HANGUL_SYLLABLE_END) {
        return 1;
    }
    return 0;
}

u32 HANGUL_GetFinalIndex(u16 ch)
{
    return (ch - HANGUL_SYLLABLE_FIRST) % HANGUL_FINAL_COUNT;
}

u16 JOSA_Select(u16 ch, u32 josa)
{
    u32 closed;

    josa &= JOSA_TYPE_MASK;
    if (HANGUL_IsSyllable(ch)) {
        u32 final = HANGUL_GetFinalIndex(ch);

        if (josa == JOSA_TYPE_RO) {
            closed = (final == 0 || final == HANGUL_FINAL_RIEUL) ? 0 : 1;
        } else {
            closed = (final == 0) ? 0 : 1;
        }
    } else if (ch >= '0' && ch <= '9') {
        u32 digit = ch - '0';

        if (josa == JOSA_TYPE_RO) {
            closed = (JOSA_DIGITS_CLOSED_RO >> digit) & 1;
        } else {
            closed = (JOSA_DIGITS_CLOSED >> digit) & 1;
        }
    } else {
        closed = 0;
    }
    return josa_ko_020A0AB8[closed][josa];
}

u16 JOSA_SelectForDecoWord(u32 marker, u32 josa)
{
    return josa_ko_020A0AB8[(JOSA_MARKERS_CLOSED >> marker) & 1][josa & JOSA_TYPE_MASK];
}

u32 HANGUL_IsHangul(u16 ch)
{
    if (HANGUL_IsJamo(ch) || HANGUL_IsSyllable(ch)) {
        return 1;
    }
    return 0;
}

/* The compatibility jamo, consonants and vowels. */
u32 HANGUL_IsJamo(u16 ch)
{
    if (ch >= HANGUL_CONSONANT_FIRST && ch < HANGUL_JAMO_END) {
        return 1;
    }
    return 0;
}

u32 HANGUL_IsConsonant(u16 ch)
{
    if (ch >= HANGUL_CONSONANT_FIRST && ch < HANGUL_VOWEL_FIRST) {
        return 1;
    }
    return 0;
}

u32 HANGUL_IsVowel(u16 ch)
{
    if (ch >= HANGUL_VOWEL_FIRST && ch < HANGUL_JAMO_END) {
        return 1;
    }
    return 0;
}

s32 HANGUL_GetInitialIndex(u16 ch)
{
    if (HANGUL_IsConsonant(ch)) {
        return initial_ko_020A7EB3[ch - HANGUL_CONSONANT_FIRST];
    }
    return -1;
}

s32 HANGUL_GetVowelIndex(u16 ch)
{
    if (HANGUL_IsVowel(ch)) {
        return ch - HANGUL_VOWEL_FIRST;
    }
    return -1;
}

s32 HANGUL_GetFinalIndexOfConsonant(u16 ch)
{
    if (HANGUL_IsConsonant(ch)) {
        return final_ko_020A7E95[ch - HANGUL_CONSONANT_FIRST];
    }
    return -1;
}

s32 HANGUL_CombineVowels(s32 first, s32 second)
{
    u32 i;

    for (i = 0; i < 7; i++) {
        if (first == combine_ko_020A7E80[i][0] && second == combine_ko_020A7E80[i][1]) {
            return combine_ko_020A7E80[i][2];
        }
    }
    return -1;
}

s32 HANGUL_CombineFinals(s32 final, s32 initial)
{
    u32 i;

    for (i = 0; i < 11; i++) {
        if (final == combine_ko_020A7ED1[i][0] && initial == combine_ko_020A7ED1[i][1]) {
            return combine_ko_020A7ED1[i][2];
        }
    }
    return -1;
}

u32 HANGUL_Decompose(u16 ch, s32 *initial, s32 *vowel, s32 *final)
{
    s32 index;

    if (!HANGUL_IsSyllable(ch)) {
        return 0;
    }
    index = ch - HANGUL_SYLLABLE_FIRST;
    if (initial != 0) {
        *initial = index / (HANGUL_VOWEL_COUNT * HANGUL_FINAL_COUNT);
    }
    if (vowel != 0) {
        *vowel = index / HANGUL_FINAL_COUNT % HANGUL_VOWEL_COUNT;
    }
    if (final != 0) {
        *final = index % HANGUL_FINAL_COUNT;
    }
    return 1;
}

u16 HANGUL_Compose(s32 initial, s32 vowel, s32 final)
{
    return HANGUL_SYLLABLE(initial, vowel, final);
}

u16 HANGUL_ComposeFromConsonantVowel(u16 consonant, u16 vowel)
{
    s32 initialIndex;
    s32 vowelIndex;

    if (!HANGUL_IsConsonant(consonant) || !HANGUL_IsVowel(vowel)) {
        return 0;
    }
    initialIndex = HANGUL_GetInitialIndex(consonant);
    if (initialIndex == -1) {
        return 0;
    }
    vowelIndex = HANGUL_GetVowelIndex(vowel);
    if (vowelIndex == -1) {
        return 0;
    }
    return HANGUL_SYLLABLE(initialIndex, vowelIndex, 0);
}

u16 HANGUL_AddFinal(u16 syllable, s32 final)
{
    if (!HANGUL_IsSyllable(syllable) || HANGUL_GetFinalIndex(syllable) != 0) {
        return 0;
    }
    return syllable + final;
}

struct HangulComposer *HANGUL_Create(struct GfFont *font, u32 heapId)
{
    struct HangulComposer *composer = GFL_HEAP_Alloc((u16)heapId, sizeof(*composer), 1, str_ko_020A7EF4, 0x40);

    composer->font = font;
    return composer;
}

void HANGUL_SetFont(struct HangulComposer *composer, struct GfFont *font)
{
    composer->font = font;
}

void HANGUL_Delete(struct HangulComposer *composer)
{
    GFL_HEAP_Free(composer);
}

/*
 * Adds one jamo to the syllable being composed.  A character that is finished
 * goes to *committed, else *committed is 0.  With isLast (no room for another
 * character), a jamo that would start a new one is refused.
 */
u32 HANGUL_Input(struct HangulComposer *composer, u16 jamo, u16 *committed, u32 isLast)
{
    u16 first;
    u16 composing;
    u16 carried;

    if (composer->count == 0) {
        HANGUL_Push(composer, jamo, jamo);
        *committed = 0;
        return 1;
    }
    HANGUL_ComposeStep(composer, composer->chars[composer->count - 1], jamo, &first, &composing, &carried);
    if (composing == 0) {
        HANGUL_Push(composer, first, jamo);
        *committed = 0;
        return 1;
    }
    if (isLast != 0) {
        *committed = 0;
        return 0;
    }
    if (carried != 0) {
        HANGUL_Clear(composer);
        HANGUL_Push(composer, carried, carried);
        HANGUL_Push(composer, composing, jamo);
    } else {
        HANGUL_Clear(composer);
        HANGUL_Push(composer, composing, jamo);
    }
    *committed = first;
    return 1;
}

u32 HANGUL_Backspace(struct HangulComposer *composer)
{
    if (composer->count != 0) {
        composer->count--;
        return 1;
    }
    return 0;
}

u16 HANGUL_Flush(struct HangulComposer *composer)
{
    u16 ch = HANGUL_GetChar(composer);

    HANGUL_Clear(composer);
    return ch;
}

void HANGUL_Clear(struct HangulComposer *composer)
{
    composer->count = 0;
}

u32 HANGUL_HasChar(const struct HangulComposer *composer)
{
    if (composer->count != 0) {
        return 1;
    }
    return 0;
}

u16 HANGUL_GetChar(const struct HangulComposer *composer)
{
    if (HANGUL_HasChar(composer)) {
        return composer->chars[composer->count - 1];
    }
    return 0;
}

u16 HANGUL_GetLength(const struct HangulComposer *composer)
{
    return composer->count;
}

void HANGUL_Push(struct HangulComposer *composer, u16 ch, u16 jamo)
{
    u32 count = composer->count;

    composer->chars[count] = ch;
    composer->keys[count] = jamo;
    composer->count = count + 1;
}

/*
 * Combines the current character with a typed jamo.  The results:
 *   one character:    *committed is it, *composing is 0
 *   two characters:   *committed is finished, *composing is the new one
 *   a final moves on: *carried is the consonant that starts *composing
 */
void HANGUL_ComposeStep(struct HangulComposer *composer, u16 current, u16 jamo, u16 *committed, u16 *composing, u16 *carried)
{
    s32 initial;
    s32 vowel;
    s32 final;
    u16 moved = 0;
    u16 result;

    if (!HANGUL_Decompose(current, &initial, &vowel, &final)) {
        if (HANGUL_IsConsonant(current) && HANGUL_IsVowel(jamo)) {
            result = HANGUL_ComposeFromConsonantVowel(current, jamo);
        } else {
            result = 0;
        }
    } else if (final != 0) {
        if (HANGUL_IsVowel(jamo)) {
            moved = composer->keys[composer->count - 1];
            result = HANGUL_ComposeFromConsonantVowel(moved, jamo);
        } else {
            final = HANGUL_CombineFinals(final, HANGUL_GetInitialIndex(jamo));
            if (final != -1) {
                result = HANGUL_Compose(initial, vowel, final);
            } else {
                result = 0;
            }
        }
    } else {
        if (HANGUL_IsConsonant(jamo)) {
            result = HANGUL_AddFinal(current, HANGUL_GetFinalIndexOfConsonant(jamo));
        } else {
            vowel = HANGUL_CombineVowels(vowel, HANGUL_GetVowelIndex(jamo));
            if (vowel != -1) {
                result = HANGUL_Compose(initial, vowel, final);
            } else {
                result = 0;
            }
        }
    }
    if (result != 0 && !GF_FONT_HasGlyph(composer->font, result)) {
        moved = 0;
        result = 0;
    }
    if (moved != 0) {
        *committed = composer->chars[composer->count - 2];
        *composing = result;
        *carried = moved;
    } else if (result != 0) {
        *committed = result;
        *composing = 0;
        *carried = 0;
    } else {
        *committed = current;
        *composing = jamo;
        *carried = 0;
    }
}

#endif
