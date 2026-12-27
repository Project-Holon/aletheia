#ifndef GAME_ARM9_HANGUL_INPUT_H
#define GAME_ARM9_HANGUL_INPUT_H

/* Korean text code of the ARM9: the particle (josa) that follows a word, and the composer that makes
 * Hangul syllables from the jamo typed in name entry and in the easy chat search. */

#include "../types.h"
#include "../version.h"

#if LANGUAGE == LANGUAGE_KOREAN

struct GfFont;
struct HangulComposer;

u32 HANGUL_IsSyllable(u16 ch);
u32 HANGUL_GetFinalIndex(u16 ch);
u16 JOSA_Select(u16 ch, u32 josa);
u16 JOSA_SelectForDecoWord(u32 marker, u32 josa);
u32 HANGUL_IsHangul(u16 ch);
u32 HANGUL_IsJamo(u16 ch);
u32 HANGUL_IsConsonant(u16 ch);
u32 HANGUL_IsVowel(u16 ch);
s32 HANGUL_GetInitialIndex(u16 ch);
s32 HANGUL_GetVowelIndex(u16 ch);
s32 HANGUL_GetFinalIndexOfConsonant(u16 ch);
s32 HANGUL_CombineVowels(s32 first, s32 second);
s32 HANGUL_CombineFinals(s32 final, s32 initial);
u32 HANGUL_Decompose(u16 ch, s32 *initial, s32 *vowel, s32 *final);
u16 HANGUL_Compose(s32 initial, s32 vowel, s32 final);
u16 HANGUL_ComposeFromConsonantVowel(u16 consonant, u16 vowel);
u16 HANGUL_AddFinal(u16 syllable, s32 final);
struct HangulComposer *HANGUL_Create(struct GfFont *font, u32 heapId);
void HANGUL_SetFont(struct HangulComposer *composer, struct GfFont *font);
void HANGUL_Delete(struct HangulComposer *composer);
u32 HANGUL_Input(struct HangulComposer *composer, u16 jamo, u16 *committed, u32 isLast);
u32 HANGUL_Backspace(struct HangulComposer *composer);
u16 HANGUL_Flush(struct HangulComposer *composer);
void HANGUL_Clear(struct HangulComposer *composer);
u32 HANGUL_HasChar(const struct HangulComposer *composer);
u16 HANGUL_GetChar(const struct HangulComposer *composer);
u16 HANGUL_GetLength(const struct HangulComposer *composer);
void HANGUL_Push(struct HangulComposer *composer, u16 ch, u16 jamo);
void HANGUL_ComposeStep(struct HangulComposer *composer, u16 current, u16 jamo, u16 *committed, u16 *composing, u16 *carried);

#endif

#endif
