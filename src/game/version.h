#ifndef GAME_VERSION_H
#define GAME_VERSION_H

/*
 * Which game the source is built for.  The build tools pass VERSION and LANGUAGE (tools/gamelink.py
 * --target white_fr, or the environment variable ALETHEIA_TARGET=white_fr; the names are in
 * tools/targets.py); without them the source is Pokemon Black in English.  A site that differs
 * between the two games reads
 *
 *     #if VERSION == VERSION_WHITE
 *     ... White ...
 *     #else
 *     ... Black ...
 *     #endif
 *
 * A site that differs between languages reads  #if LANGUAGE == LANGUAGE_FRENCH.
 */
#define VERSION_BLACK 1
#define VERSION_WHITE 2

/*
 * A PC build with no VERSION given plays both games: it reads the game from g_pm_version
 * (VERSION_BLACK or VERSION_WHITE), which the port sets before the game's first frame.  The DS
 * builds and a PC build with VERSION given keep the game a constant.
 */
#if !defined(__MWERKS__) && !defined(VERSION)
#define PM_VERSION_RUNTIME 1
extern int g_pm_version;
#define PM_VERSION_IS(version) (g_pm_version == (version))
#else
#define PM_VERSION_RUNTIME 0
#endif

#ifndef VERSION
#define VERSION VERSION_BLACK
#endif

#if !PM_VERSION_RUNTIME
#define PM_VERSION_IS(version) (VERSION == (version))
#endif

/* A value that differs between the two games. */
#define PM_VERSION_BW(black, white) (PM_VERSION_IS(VERSION_WHITE) ? (white) : (black))

/* The game's own language ids (the language field of the player record). */
#define LANGUAGE_JAPANESE 1
#define LANGUAGE_ENGLISH 2
#define LANGUAGE_FRENCH 3
#define LANGUAGE_ITALIAN 4
#define LANGUAGE_GERMAN 5
#define LANGUAGE_SPANISH 7
#define LANGUAGE_KOREAN 8

/*
 * A PC build with no LANGUAGE given plays every European cartridge: it is compiled with the
 * English layout and reads the cartridge's language from g_pm_language, which the port sets
 * before the game's first frame.  The DS builds and a PC build with LANGUAGE given keep the
 * language a constant.  Japanese is not part of the run-time choice.
 */
#if !defined(__MWERKS__) && !defined(LANGUAGE)
#define PM_LANGUAGE_RUNTIME 1
extern int g_pm_language;
#define PM_LANGUAGE_IS(lang) (g_pm_language == (lang))
#else
#define PM_LANGUAGE_RUNTIME 0
#endif

#ifndef LANGUAGE
#define LANGUAGE LANGUAGE_ENGLISH
#endif

#if !PM_LANGUAGE_RUNTIME
#define PM_LANGUAGE_IS(lang) (LANGUAGE == (lang))
#endif

/* A value that differs between the English and European cartridges (Japanese uses the English
 * value unless the site says otherwise). */
#define PM_LANG_EU(english, french, german, italian, spanish) \
    (PM_LANGUAGE_IS(LANGUAGE_FRENCH) ? (french) : PM_LANGUAGE_IS(LANGUAGE_GERMAN) ? (german) : \
     PM_LANGUAGE_IS(LANGUAGE_ITALIAN) ? (italian) : PM_LANGUAGE_IS(LANGUAGE_SPANISH) ? (spanish) : (english))

#if PM_LANGUAGE_RUNTIME
#define PM_LANG_ID g_pm_language    /* the cartridge's language id */
#else
#define PM_LANG_ID LANGUAGE
#endif

/* French, Italian and German write a month as its name in dates; English and Spanish as a
 * number.  Some screens keep their own rule (wifibattlematch_view.c, gimmick_obj_elboard.c). */
#define PM_LANG_MONTH_AS_NAME (PM_LANGUAGE_IS(LANGUAGE_FRENCH) || PM_LANGUAGE_IS(LANGUAGE_ITALIAN) || PM_LANGUAGE_IS(LANGUAGE_GERMAN))

/* Constants that differ between the two games (Black's value first). */
#define PM_VERSION_ID PM_VERSION_BW(21, 20)                 /* the game's version id */
#define MSG_PROFANITY_NOTICE PM_VERSION_BW(15, 14)          /* message index of the word-filter notice */
#define PM_VERSION_BIT PM_VERSION_BW(2, 1)                  /* this game's bit in a per-version availability flag */
#define PM_VERSION_MASK PM_VERSION_BW(0x200000, 0x100000)   /* 1 << PM_VERSION_ID, the version bit of the Wi-Fi flags */
#define PM_VERSION_LEGEND_SPECIES PM_VERSION_BW(0x283, 0x284) /* the cover legendary: Reshiram, Zekrom */

/* Printed numbers: Japanese uses full-width digits by default, the other languages half-width
 * (the isHalfWidth argument of WORDSET_SetSlotNumber).  A site that always uses one width keeps
 * its literal. */
#if LANGUAGE == LANGUAGE_JAPANESE
#define PM_LANG_HALF_WIDTH_DIGITS 0
#else
#define PM_LANG_HALF_WIDTH_DIGITS 1
#endif

/* A source line number the code passes on (heap allocations, state changes, failed checks).
 * The Japanese cartridge was built from an earlier revision of the same files, so its line
 * numbers are smaller: each site names both. */
#if LANGUAGE == LANGUAGE_JAPANESE
#define PM_SRC_LINE(english, japanese) (japanese)
#else
#define PM_SRC_LINE(english, japanese) (english)
#endif

/* Any other value that is different in the Japanese cartridge only: the Japanese value, else
 * the English one.  The Japanese failed checks pass a file name, a line and the expression
 * (strings named by their black_ja address, str_ja_XXXXXXXX), where the others pass one empty
 * string and line 0:
 *     GF_PANIC_Fail(PM_LANG_JA(str, str_ja_02201034), PM_SRC_LINE(0, 0x202), PM_LANG_JA(str, str_ja_02201060)); */
#if LANGUAGE == LANGUAGE_JAPANESE
#define PM_LANG_JA(english, japanese) (japanese)
#else
#define PM_LANG_JA(english, japanese) (english)
#endif

/* A value that the Japanese and Korean cartridges share: a name is 5 characters in both, not 10. */
#if LANGUAGE == LANGUAGE_JAPANESE || LANGUAGE == LANGUAGE_KOREAN
#define PM_LANG_JA_KO(other, japanese_korean) (japanese_korean)
#else
#define PM_LANG_JA_KO(other, japanese_korean) (other)
#endif

/* A value that is different in the Korean cartridge only. */
#if LANGUAGE == LANGUAGE_KOREAN
#define PM_LANG_KO(other, korean) (korean)
#else
#define PM_LANG_KO(other, korean) (other)
#endif

/* Wi-Fi match key: players are matched only with the same language and version. */
#define PM_LANG_VERSION_KEY ((PM_LANG_ID << 16) | PM_VERSION_ID)

#endif
