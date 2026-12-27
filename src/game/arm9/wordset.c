/*
 * file:     wordset.c
 * unit:     yes
 * function: WORDSET_Create, WORDSET_Delete, WORDSET_Init, WORDSET_ResetSlot, WORDSET_SetSlotText, WORDSET_SetSlotFromMessage, WORDSET_SetSlotTag, WORDSET_SetSlotSpeciesName, WORDSET_SetSlotMonSpeciesName, WORDSET_SetSlotMonNameAlt, WORDSET_SetSlotFromMsg119, WORDSET_SetSlotMonNameEx, WORDSET_SetSlotMonNickname, WORDSET_SetSlotMonNicknameAlt, WORDSET_SetSlotFromMsgCB, WORDSET_SetSlotFromMsg36, WORDSET_SetSlotFromMsg117, WORDSET_SetSlotFromMsg118, WORDSET_SetSlotFromBank, WORDSET_SetSlotFromMsgB6, WORDSET_SetSlotFromMsg18, WORDSET_SetSlotNumber, WORDSET_SetSlotPmsWord, WORDSET_SetSlotMarkerFlag, WORDSET_SetSlotFromMsgC7, WORDSET_SetSlotMyStatus, WORDSET_SetSlotFromMsgE7, WORDSET_SetSlotFromKeyedMessage, WORDSET_SetSlotFromMsgBF, WORDSET_SetSlotPokeData, WORDSET_SetSlotFromMsg11B, WORDSET_SetSlotFromMsgBE, WORDSET_SetSlotFromMsgB4, WORDSET_SetSlotFromMsg37, WORDSET_SetSlotFromMsg59, WORDSET_SetSlotBoxName, WORDSET_SetSlotFromMsgA0, WORDSET_SetSlotFromMsg2B, WORDSET_SetSlotFromMsg00, WORDSET_SetSlotFromMsg38, WORDSET_SetSlotWeekday, WORDSET_SetSlotMonth, WORDSET_CopyTaggedText, WORDSET_ClearAllSlots, WORDSET_LoadSpeciesNameBank, WORDSET_FormatNumber, WORDSET_CopyString, WORDSET_IsStringEqual, WORDSET_IsPackedString, WORDSET_AppendUnpackedString
 * address:  0x0201EC74
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from gf_font.c by tools/splitfile.py.
 *
 * symbols:
 *   STRBUF_GetChars  0x02045A90  arm
 *   STRBUF_Clear  0x0204581C  arm
 *   STRBUF_AppendChar  0x02045AFC  arm
 *   GFL_HEAP_Alloc 0x02030734 arm
 *   GFL_HEAP_Free  0x020307B0  arm
 *   gWordsetFileName  0x020A7364  data  a1
 *   STRBUF_Create   0x020457B0  arm
 *   gSpeciesNameBank   0x020A7370  data
 *   PMSI_PARAM_ValidateDecoValue  0x0202473C  thumb
 *   NATION_AREA_GetAreaMsgBank  0x02025B94  thumb
 *   gDigitGlyphsFullWidth     0x0209E784  data
 *   gDigitGlyphsHalfWidth     0x0209E758  data
 *   gPowersOfTen     0x0209E838  data
 *   gPackedCharTable  0x0209E864  data
 *   PMSI_PARAM_ValidateWord  0x020246C8  thumb
 *   PMS_WORD_LoadString  0x02024838  thumb
 *   STRBUF_Append  0x02045AA8  arm
 *   MYSTATUS_NameToStrbuf  0x02008500  thumb
 *   STRBUF_Delete  0x02045808  arm
 *   STRBUF_Copy  0x02045838  arm
 *   STRBUF_GetLength  0x020458F8  arm
 *   STRBUF_GetEosChar  0x02045A98  arm
 *   MSGDATA_Delete  0x02045C04  arm
 *   TPOKE_DATA_GetRecordField  0x0202A230  thumb
 *   PRINTSYS_GetTagChar 0x0201D5C4 thumb arm9
 *   PRINTSYS_IsWordSlotTag 0x0201D5CC thumb arm9
 *   PRINTSYS_AppendTag 0x0201D60C thumb arm9
 *   PRINTSYS_GetTagParam 0x0201D670 thumb arm9
 *   PRINTSYS_SkipTag 0x0201D688 thumb arm9
 *   POKE_TOOL_GetPartyValue  0x02017E1C  thumb
 *   POKE_TOOL_GetBoxValue  0x02017E88  thumb
 *   MSGDATA_CreateFromArchive  0x02045B38  arm
 *   BOX_SAVEDATA_GetBoxName  0x0200785C  thumb
 *   MSGDATA_GetMessageCount  0x02045F50  arm
 *   MSGDATA_ReadString  0x02045CAC  arm
 *   _u32_div_f                   0x0209C2B0  arm
 *   MSGDATA_ReadUnits  0x02045F5C  arm
 *   JOSA_Select  0x0202FC40  thumb ko
 *   JOSA_SelectForDecoWord  0x0202FCA8  thumb ko
 */
#include "../version.h"
#include "hangul_input.h"

/* Message banks that the Japanese cartridge numbers one off. */
#if LANGUAGE == LANGUAGE_JAPANESE
#define WORDSET_BANK_CB 0xCC
#define WORDSET_BANK_18 0x19
#else
#define WORDSET_BANK_CB 0xCB
#define WORDSET_BANK_18 0x18
#endif
#include "gf_font_shared_types.h"

struct MsgBank;

struct PackedLimits {
    u32 tableEndCode;
    u32 tableByteBias;
    u32 invalidFromCode;
};

#include "strbuf.h"




#include "gfl_heap_wrap.h"



#include "mi_memory.h"
struct PokemonParam;

#include "poke_tool.h"
struct BoxPokemon;




#include "msgdata.h"



#include "pmsi_param.h"


#include "pms_word.h"


#include "mystatus.h"

#include "bmp_oam.h"

#include "tpoke_data.h"
struct GameData;

#include "box_savedata.h"




#include "printsys.h"





struct WordSet *WORDSET_Create(u32 slotCount, u32 textCapacity, u16 heapId);

u32 WORDSET_Delete(struct WordSet *words);

void WORDSET_Init(struct WordTag *tag);

void WORDSET_ResetSlot(struct WordSet *words, u32 slot);

void WORDSET_SetSlotText(struct WordSet *words, u32 slot, struct Strbuf *src, const struct WordTag *tag);

void WORDSET_SetSlotFromMessage(struct WordSet *words, u32 slot, u32 messageId, u32 entryIndex);

void WORDSET_SetSlotTag(struct WordSet *words, u32 slot, struct Strbuf *src, u32 grammarCase, u32 isPlural, u32 gender);

void WORDSET_SetSlotSpeciesName(struct WordSet *words, u32 slot, u16 speciesId);

void WORDSET_SetSlotMonSpeciesName(struct WordSet *words, u32 slot, void *mon);

void WORDSET_SetSlotMonNameAlt(struct WordSet *words, u32 slot, void *mon);

void WORDSET_SetSlotFromMsg119(struct WordSet *words, u32 slot, u16 entryIndex);

void WORDSET_SetSlotMonNameEx(struct WordSet *words, u32 slot, void *mon);

void WORDSET_SetSlotMonNickname(struct WordSet *words, u32 slot, void *mon);

void WORDSET_SetSlotMonNicknameAlt(struct WordSet *words, u32 slot, void *mon);

void WORDSET_SetSlotFromMsgCB(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg36(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg117(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg118(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromBank(struct WordSet *words, u32 slot, u32 entryIndex, u32 useFirstBank, u32 useSecondBank);

void WORDSET_SetSlotFromMsgB6(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg18(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotNumber(struct WordSet *words, u32 slot, u32 number, u32 topDigitIndex, u32 padMode, u32 isHalfWidth);

void WORDSET_SetSlotPmsWord(struct WordSet *words, u32 slot, u32 pmsWord);

void WORDSET_SetSlotMarkerFlag(struct WordSet *words, u32 slot, u32 markerFlag);

void WORDSET_SetSlotFromMsgC7(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotMyStatus(struct WordSet *words, u32 slot, void *source);

void WORDSET_SetSlotFromMsgE7(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromKeyedMessage(struct WordSet *words, u32 slot, u32 key, u32 entryIndex);

void WORDSET_SetSlotFromMsgBF(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotPokeData(struct WordSet *words, u32 slot, u32 trainerId);

#if LANGUAGE != LANGUAGE_JAPANESE
void WORDSET_SetSlotFromMsg11B(struct WordSet *words, u32 slot, u32 entryIndex);
#endif

void WORDSET_SetSlotFromMsgBE(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsgB4(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg37(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg59(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotBoxName(struct WordSet *words, u32 slot, void *save, u32 boxIndex);

void WORDSET_SetSlotFromMsgA0(struct WordSet *words, u32 slot, s32 entryIndex);

void WORDSET_SetSlotFromMsg2B(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotFromMsg00(struct WordSet *words, u32 slot, u8 entryIndex);

void WORDSET_SetSlotFromMsg38(struct WordSet *words, u32 slot, u32 entryIndex);

void WORDSET_SetSlotWeekday(struct WordSet *words, u32 slot, u32 entryIndex);

#if LANGUAGE != LANGUAGE_JAPANESE && LANGUAGE != LANGUAGE_KOREAN
void WORDSET_SetSlotMonth(struct WordSet *words, u32 slot, u32 entryIndex);
#endif

void WORDSET_CopyTaggedText(struct WordSet *words, struct Strbuf *dst, struct Strbuf *src);

void WORDSET_ClearAllSlots(struct WordSet *words);

void WORDSET_LoadSpeciesNameBank(u16 heapId);

void WORDSET_FormatNumber(struct Strbuf *text, s32 number, u32 topDigitIndex, u32 padMode, u32 isHalfWidth);

void WORDSET_CopyString(const u16 *src, u16 *dst, u32 maxLength);

u32 WORDSET_IsStringEqual(const u16 *left, const u16 *right);

u32 WORDSET_IsPackedString(struct Strbuf *text);

void WORDSET_AppendUnpackedString(struct Strbuf *dst, struct Strbuf *src);

extern char gWordsetFileName[];

extern void *gSpeciesNameBank;

extern u16  gDigitGlyphsFullWidth[];

extern u16  gDigitGlyphsHalfWidth[];

extern u32  gPowersOfTen[];

extern const u16 gPackedCharTable[];

#if LANGUAGE == LANGUAGE_KOREAN
/*
 * Message 0x13 of bank 0xB0 is a word whose particle is chosen as if it ended
 * in the syllable U+C5D4, not from its own last character.
 */
#define JOSA_EXCEPTION_LENGTH 0x10
#define JOSA_EXCEPTION_READING 0xC5D4

/* The bit of a tag's particle code that ends the output with a 0xBD tag of kind 1. */
#define JOSA_FLAG_APPEND_TAG 0x10

extern struct {
    u32 loaded;
    u16 word[JOSA_EXCEPTION_LENGTH];
} josaException_ko_02146E68;

void WORDSET_LoadJosaException(u16 heapId);
u16 WORDSET_GetLastChar(struct Strbuf *text, u32 start);

#endif

/*
 * wordset.c's constructor, the function src/matched/unit_0201EC64.c tail
 * calls with the default counts (8 slots, 0x20 bytes of string each).  It
 * allocates a 0x10-byte header and an array of `n` 0xc-byte WordSlot records
 * through the debug allocator GFL_HEAP_Alloc(heap, size, flag, file, line),
 * gives the header and every entry a string object from STRBUF_Create, and
 * returns 0 as soon as any allocation fails.
 *
 * The `__FILE__` argument is 0x020A7364, "wordset.c", and IS attestable by
 * the `string` class: the six bytes before it are the NUL terminator of
 * "gf_font.c" plus padding, so the run start is fixed from outside this
 * range (unlike the tables of
 * docs/idioms/a-string-after-a-data-table-has-no-witness.md).
 *
 * TWO LEVERS, both of which the earlier pass in docs/notes/pkt_0201EC74.c.txt
 * missed and which together took the function from 152 bytes / 65 differing
 * rows to EXACT:
 *
 *  - **The failure path is a `goto fail;` chain with ONE `return 0;` at the
 *    end.**  Every failure return in the image lands on the single epilogue
 *    at 0x0201ECFA.  Written as four separate `return 0;` statements the
 *    compiler materialises the epilogue inline at the FIRST failure site and
 *    branches over the copy, which is eight bytes too long and reshuffles
 *    the two callee-saved slots (the pool word lands in r7 and the parameter
 *    copy of `n` in r5, the opposite of the image).  This is the explicit
 *    `goto` case of
 *    docs/idioms/guards-separated-by-statements-share-an-exit-only-through-goto.md:
 *    statements sit between the guards, so nothing else reproduces the
 *    shared exit.  That alone brings the compile to 144 bytes and 14
 *    differing bytes.
 *
 *  - **`heap` is `u8`, not `u32`.**  With `u32` the prologue schedules the
 *    three argument spills and the pool load in a different order
 *    (`ldr r5,[pc]` ahead of `adds r7,r0,#0`, and `str r1,[sp,#4]` ahead of
 *    `str r2,[sp,#8]`), fourteen bytes across the prologue and the first
 *    store pair.  Narrowing the parameter changes nothing about the code
 *    that runs -- the value is spilled to sp+8 untruncated and read back as
 *    a word for `p->heap = heap` -- but it changes the order mwccarm's value
 *    numbering creates the three incoming values in, which is what the
 *    prologue schedule follows.  This is the family's heap-id width seen
 *    once more: WORDSET_LoadSpeciesNameBank in src/matched/unit_0201F31C.c takes its heap
 *    as u16 for the same class of reason.
 *
 *    Found by tools/permuter.py (--mode hill --budget 800 --jobs 8 --types),
 *    which reported `type:p(heap:u32->u8)` at compile 244 of 800:
 *      baseline  DIFF   asm=855  bytes-out=14  size=144/144
 *      244       EXACT  asm=0    bytes-out=0   size=144/144
 *
 * STRBUF_Create is ARM, not Thumb.
 *
 * Addresses are Black-image addresses.  Nothing here reads a version flag or
 * a species table; the two counts are the caller's, not content constants.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/WORDSET_Create.c \
 *       --func WORDSET_Create --addr 0x0201EC74 --cc 1.1p1 --thumb
 */
struct WordSet *WORDSET_Create(u32 slotCount, u32 textCapacity, u16 heapId)
{
    struct WordSet *words;
    u32 slot;

#if LANGUAGE == LANGUAGE_KOREAN
    WORDSET_LoadJosaException(heapId);
#endif
    slot = 0;
    words = GFL_HEAP_Alloc(heapId, sizeof(*words), 0, gWordsetFileName, PM_SRC_LINE(0x9F, 0x9F - 40));
    if (words == 0) {
        goto fail;
    }
    words->slotCount = slotCount;
    words->heapId = heapId;
    words->scratch = STRBUF_Create(textCapacity, heapId);
    if (words->scratch == 0) {
        goto fail;
    }
    words->slots = GFL_HEAP_Alloc(heapId, slotCount * sizeof(*words->slots), slot, gWordsetFileName, PM_SRC_LINE(0xA8, 0xA8 - 40));
    if (words->slots == 0) {
        goto fail;
    }
    while (slot < slotCount) {
        WORDSET_Init(&words->slots[slot].tag);
        words->slots[slot].text = STRBUF_Create(textCapacity, heapId);
        if (words->slots[slot].text == 0) {
            break;
        }
        slot++;
    }
    if (slot != slotCount) {
        goto fail;
    }
    return words;
fail:
    return 0;
}

/*
 * A whole translation unit, matched as one byte range.
 *
 *           WORDSET_SetSlotFromMessage, WORDSET_SetSlotTag, WORDSET_SetSlotSpeciesName, WORDSET_SetSlotMonSpeciesName,
 *           WORDSET_SetSlotMonNameAlt, WORDSET_SetSlotFromMsg119, WORDSET_SetSlotMonNameEx, WORDSET_SetSlotMonNickname,
 *           WORDSET_SetSlotMonNicknameAlt, WORDSET_SetSlotFromMsgCB, WORDSET_SetSlotFromMsg36, WORDSET_SetSlotFromMsg117,
 *           WORDSET_SetSlotFromMsg118, WORDSET_SetSlotFromBank, WORDSET_SetSlotFromMsgB6, WORDSET_SetSlotFromMsg18,
 *           WORDSET_SetSlotNumber, WORDSET_SetSlotPmsWord
 *
 * 760 bytes, 0x0201ED04..0x0201EFFC, 22 functions, the body of wordset.c.
 * The file name is attested at the constructor 0x0201EC74, which is just
 * before this range and is a near miss; see src/matched/unit_0201EC64.c.
 *
 * The object is a small table of substitution slots:
 *
 *     struct WordSet { u32 slotCount; u32 heapId; struct WordSlot *slots;
 *                      struct Strbuf *scratch; };
 *     struct WordSlot { struct WordTag tag; struct Strbuf *text; };     // 12 bytes
 *
 * and every setter in the file ends the same way, by handing a rendered
 * string to WORDSET_SetSlotText, which copies the caller's five-byte Tag into the
 * slot (or clears it when the caller passes NULL) and then copies the string
 * itself.  The five-byte tag is not a scalar: the byte at +3 is two
 * bitfields, a seven-bit value and a one-bit flag, which is what the
 * `ldrb`/`bics #0x7F`/`orrs` and `ldrb`/`bics #0x80`/`lsls #0x1F` pairs in
 * WORDSET_SetSlotTag are.  Writing that byte as a plain u8 with masks costs a pool
 * word and an `ands` for each of the two fields
 * (docs/idioms/shift-pair-with-no-matching-type-is-a-bitfield.md is the same
 * effect on the reading side).
 *
 * WORDSET_Init is the tag clear and takes a `struct WordTag *`, not a
 * `struct WordSlot *`: WORDSET_SetSlotTag calls it on a bare stack local, which is
 * what fixes the parameter type.  The two are the same address for an entry,
 * so the distinction is only visible at that one call site.
 *
 * WORDSET_SetSlotSpeciesName reaches a file-scope pointer at 0x020A7370.  Exactly two
 * literal pools in the image hold that address, this function's and
 * WORDSET_LoadSpeciesNameBank's in src/matched/unit_0201F0F8.c, so each file is the other's
 * `literal` witness and the two may not be merged into one range.
 *
 * WORDSET_SetSlotFromBank is three separate early returns rather than one conjunction:
 * each `bl` is followed by its own `pop`, which is the shape
 * docs/idioms/guard-chain-sharing-one-exit-block-is-a-single-conjunction.md
 * records for a chain the compiler does not tail-merge.
 *
 * Addresses are Black-image addresses.  POKE_TOOL_GetPartyValue and POKE_TOOL_GetBoxValue are
 * the pair of species-keyed getters this file reads names through; they are
 * not resolved here and nothing in this range reads a version flag or an
 * exclusive-species table directly, but any renaming of those two should be
 * checked against Pokemon White.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201ED04.c  *       --addr 0x0201ED04 --thumb
 */
u32 WORDSET_Delete(struct WordSet *words)
{
    u32 slot;

    if (words->slots != 0) {
        for (slot = 0; slot < words->slotCount; slot++) {
            if (words->slots[slot].text == 0) {
                break;
            }
            STRBUF_Delete(words->slots[slot].text);
        }
        GFL_HEAP_Free(words->slots);
    }
    if (words->scratch != 0) {
        STRBUF_Delete(words->scratch);
    }
    words->slotCount = 0;
    return GFL_HEAP_Free(words);
}

void WORDSET_Init(struct WordTag *tag)
{
    MI_CpuFill8(tag, 0, 5);
    tag->addsMarker = 0;
}

void WORDSET_ResetSlot(struct WordSet *words, u32 slot)
{
    WORDSET_Init(&words->slots[slot].tag);
    STRBUF_Clear(words->slots[slot].text);
}

#if LANGUAGE == LANGUAGE_KOREAN
void WORDSET_LoadJosaException(u16 heapId)
{
    struct MsgBank *bank;

    if (josaException_ko_02146E68.loaded == 0) {
        bank = MSGDATA_CreateFromArchive(0, 2, 0xB0, heapId);
        if (bank != 0) {
            MSGDATA_ReadUnits(bank, 0x13, josaException_ko_02146E68.word, JOSA_EXCEPTION_LENGTH);
            MSGDATA_Delete(bank);
            josaException_ko_02146E68.loaded = 1;
        } else {
            josaException_ko_02146E68.word[0] = STRBUF_GetEosChar();
        }
    }
}
#endif

void WORDSET_SetSlotText(struct WordSet *words, u32 slot, struct Strbuf *src,
                   const struct WordTag *tag)
{
    if (slot < words->slotCount) {
        if (tag != 0) {
            words->slots[slot].tag = *tag;
        } else {
            WORDSET_Init(&words->slots[slot].tag);
        }
        STRBUF_Copy(words->slots[slot].text, src);
    }
}

void WORDSET_SetSlotFromMessage(struct WordSet *words, u32 slot, u32 messageId, u32 entryIndex)
{
    struct MsgBank *bank = MSGDATA_CreateFromArchive(0, 2, (u16)messageId, (u16)words->heapId);

    if (bank != 0) {
        MSGDATA_ReadString(bank, entryIndex, words->scratch);
        WORDSET_SetSlotText(words, slot, words->scratch, 0);
        MSGDATA_Delete(bank);
    }
}

void WORDSET_SetSlotTag(struct WordSet *words, u32 slot, struct Strbuf *src, u32 grammarCase, u32 isPlural, u32 gender)
{
    struct WordTag tag;

    WORDSET_Init(&tag);
    tag.grammarCase = grammarCase;
    tag.isSingular = (isPlural == 0);
    WORDSET_SetSlotText(words, slot, src, &tag);
}

void WORDSET_SetSlotSpeciesName(struct WordSet *words, u32 slot, u16 speciesId)
{
    MSGDATA_ReadString(gSpeciesNameBank, speciesId, words->scratch);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotMonSpeciesName(struct WordSet *words, u32 slot, void *mon)
{
    WORDSET_SetSlotSpeciesName(words, slot, POKE_TOOL_GetPartyValue(mon, 5, 0));
}

void WORDSET_SetSlotMonNameAlt(struct WordSet *words, u32 slot, void *mon)
{
    WORDSET_SetSlotSpeciesName(words, slot, POKE_TOOL_GetBoxValue(mon, 5, 0));
}

#if LANGUAGE != LANGUAGE_JAPANESE
/* Outside English the species-name bank is read directly. */
void WORDSET_SetSlotFromMsg119(struct WordSet *words, u32 slot, u16 entryIndex)
{
    if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
        WORDSET_SetSlotFromMessage(words, slot, 0x119, entryIndex);
    } else {
        WORDSET_SetSlotSpeciesName(words, slot, entryIndex);
    }
}

void WORDSET_SetSlotMonNameEx(struct WordSet *words, u32 slot, void *mon)
{
    if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
        WORDSET_SetSlotFromMsg119(words, slot, (u16)POKE_TOOL_GetPartyValue(mon, 5, 0));
    } else {
        WORDSET_SetSlotMonSpeciesName(words, slot, mon);
    }
}
#endif

void WORDSET_SetSlotMonNickname(struct WordSet *words, u32 slot, void *mon)
{
    POKE_TOOL_GetPartyValue(mon, 0x73, (uptr)words->scratch);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotMonNicknameAlt(struct WordSet *words, u32 slot, void *mon)
{
    POKE_TOOL_GetBoxValue(mon, 0x73, (uptr)words->scratch);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotFromMsgCB(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, WORDSET_BANK_CB, entryIndex);
}

void WORDSET_SetSlotFromMsg36(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0x36, entryIndex);
}

#if LANGUAGE != LANGUAGE_JAPANESE
void WORDSET_SetSlotFromMsg117(struct WordSet *words, u32 slot, u32 entryIndex)
{
    if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
        WORDSET_SetSlotFromMessage(words, slot, 0x117, entryIndex);
    } else {
        WORDSET_SetSlotFromMsg36(words, slot, entryIndex);
    }
}

void WORDSET_SetSlotFromMsg118(struct WordSet *words, u32 slot, u32 entryIndex)
{
#if LANGUAGE == LANGUAGE_KOREAN
    WORDSET_SetSlotFromMsg36(words, slot, entryIndex);
#else
    WORDSET_SetSlotFromMessage(words, slot, 0x118, entryIndex);
#endif
}

void WORDSET_SetSlotFromBank(struct WordSet *words, u32 slot, u32 entryIndex, u32 useFirstBank, u32 useSecondBank)
{
    if (useFirstBank != 0) {
        WORDSET_SetSlotFromMsg118(words, slot, entryIndex);
        return;
    }
    if (useSecondBank != 0) {
        WORDSET_SetSlotFromMsg117(words, slot, entryIndex);
        return;
    }
    WORDSET_SetSlotFromMsg36(words, slot, entryIndex);
}

#endif

void WORDSET_SetSlotFromMsgB6(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0xB6, entryIndex);
}

void WORDSET_SetSlotFromMsg18(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, WORDSET_BANK_18, entryIndex);
}

void WORDSET_SetSlotNumber(struct WordSet *words, u32 slot, u32 number, u32 topDigitIndex, u32 padMode, u32 isHalfWidth)
{
    WORDSET_FormatNumber(words->scratch, number, topDigitIndex, padMode, isHalfWidth);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotPmsWord(struct WordSet *words, u32 slot, u32 pmsWord)
{
    u16 word = pmsWord;

    PMSI_PARAM_ValidateWord(&word, 0, 0);
    PMS_WORD_LoadString((u16)word, words->scratch, (u16)words->heapId);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

/*
 * Promoted from src/pending/WORDSET_SetSlotMarkerFlag.c: every concrete byte was
 * already reproduced, and the one relocation, the call to
 * PMSI_PARAM_ValidateDecoValue, was capped at MATCH because the only branch to that
 * address anywhere in the image is the one inside this function. Now
 * that src/matched/PMSI_PARAM_ValidateDecoValue.c is an EXACT entry, the `matched` class
 * attests the call without needing a second caller (docs/MATCHING.md,
 * "the matched class"), and this file closes to EXACT.
 *
 * The last function of wordset.c's body: it normalises a value through
 * PMSI_PARAM_ValidateDecoValue and stores the result into the one-byte flag of the
 * slot's tag. The value is passed by address, so it lives on the stack
 * and is read back after the call; the `str r2, [sp]` before the call and
 * the `ldr r2, [sp]` after it are that, not a spill.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/WORDSET_SetSlotMarkerFlag.c \
 *       --func WORDSET_SetSlotMarkerFlag --addr 0x0201EFFC --cc 1.1p1 --thumb
 */
void WORDSET_SetSlotMarkerFlag(struct WordSet *words, u32 slot, u32 markerFlag)
{
    u32 flag = markerFlag;

    PMSI_PARAM_ValidateDecoValue(&flag, 0);
    if (slot < words->slotCount) {
        words->slots[slot].tag.addsMarker = flag;
    }
}

/*
 * Three of the wordset.c setters, cut off at 0x0201F094 because the function
 * there is the only caller of 0x02025B94 anywhere in the image and so cannot
 * be attested; see src/pending/WORDSET_SetSlotFromKeyedMessage.c.  The rest of the run continues
 * in src/matched/unit_0201F0F8.c.
 *
 * WORDSET_SetSlotFromMsgE7 renders message 0xE7 with an argument and falls back to
 * clearing the slot when the argument is out of the message's own range; the
 * `bhs` is the unsigned compare against MSGDATA_GetMessageCount's result, and the
 * fall-through arm is the in-range one
 * (docs/idioms/the-fall-through-arm-is-the-source-order.md).
 *
 * The call to WORDSET_ResetSlot is carried by the `matched` class: its only six
 * callers in the image are all inside this packet, so no cut reaches it, but
 * src/matched/unit_0201ED04.c is an EXACT entry covering that address.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201F020.c  *       --addr 0x0201F020 --thumb
 */
void WORDSET_SetSlotFromMsgC7(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0xC7, entryIndex);
}

void WORDSET_SetSlotMyStatus(struct WordSet *words, u32 slot, void *source)
{
    MYSTATUS_NameToStrbuf(source, words->scratch);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotFromMsgE7(struct WordSet *words, u32 slot, u32 entryIndex)
{
    struct MsgBank *bank = MSGDATA_CreateFromArchive(0, 2, (u16)0xE7, (u16)words->heapId);

    if (bank != 0) {
        if (entryIndex < MSGDATA_GetMessageCount(bank)) {
            MSGDATA_ReadString(bank, entryIndex, words->scratch);
            WORDSET_SetSlotText(words, slot, words->scratch, 0);
        } else {
            WORDSET_ResetSlot(words, slot);
        }
        MSGDATA_Delete(bank);
    }
}

/*
 * Promoted from src/pending/WORDSET_SetSlotFromKeyedMessage.c: every concrete byte was
 * already reproduced, and the one relocation, the call to
 * NATION_AREA_GetAreaMsgBank, was capped at MATCH because the only branch to that
 * address anywhere in the image is the one inside this function. Now
 * that src/matched/NATION_AREA_GetAreaMsgBank.c is an EXACT entry, the `matched` class
 * attests the call without needing a second caller, and this file closes
 * to EXACT.
 *
 * A wordset.c setter that maps a caller value to a message id through
 * NATION_AREA_GetAreaMsgBank and renders it. That is why the wordset.c setter run is
 * committed as src/matched/unit_0201F020.c and
 * src/matched/unit_0201F0F8.c with this function left out between them;
 * it can now be folded back in on a future pass.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/WORDSET_SetSlotFromKeyedMessage.c \
 *       --func WORDSET_SetSlotFromKeyedMessage --addr 0x0201F094 --cc 1.1p1 --thumb
 */
void WORDSET_SetSlotFromKeyedMessage(struct WordSet *words, u32 slot, u32 key, u32 entryIndex)
{
    u32 messageId = NATION_AREA_GetAreaMsgBank(key);
    struct MsgBank *bank;

    if (messageId != 0 && entryIndex != 0) {
        bank = MSGDATA_CreateFromArchive(0, 2, (u16)messageId, (u16)words->heapId);
        if (bank != 0) {
            if (entryIndex < MSGDATA_GetMessageCount(bank)) {
                MSGDATA_ReadString(bank, entryIndex, words->scratch);
                WORDSET_SetSlotText(words, slot, words->scratch, 0);
                MSGDATA_Delete(bank);
                return;
            }
            MSGDATA_Delete(bank);
        }
    }
    WORDSET_ResetSlot(words, slot);
}

/*
 *           WORDSET_SetSlotFromMsgB4, WORDSET_SetSlotFromMsg37, WORDSET_SetSlotFromMsg59, WORDSET_SetSlotBoxName,
 *           WORDSET_SetSlotFromMsgA0, WORDSET_SetSlotFromMsg2B, WORDSET_SetSlotFromMsg00, WORDSET_SetSlotFromMsg38,
 *           WORDSET_SetSlotWeekday, WORDSET_SetSlotMonth
 *
 * The second half of the wordset.c setter run, 0x0201F0F8..0x0201F250.
 * Every one of these is the same shape: clamp or range-check the caller's
 * value, then render one message id through WORDSET_SetSlotFromMessage.  The constants are
 * message ids and the ones above 255 (0x116, 0x11B, 0x1CD) arrive from the
 * function's own literal pool because Thumb's `movs` immediate stops at 255;
 * they are plain numbers, not relocations, which is the negative case of
 * docs/idioms/a-pooled-small-constant-argument-is-a-linker-symbol.md.
 *
 * WORDSET_SetSlotFromMsgA0 clamps with a signed `blt`, so its value parameter is `s32`
 * while every other clamp in the file is an unsigned `bls`/`bhi`.
 *
 * WORDSET_SetSlotWeekday clears the slot unconditionally before the range check and
 * only overwrites it when the id is in range, so a caller with an
 * out-of-range id leaks the rendered string; that is what the bytes say and
 * it is reproduced here rather than tidied.
 *
 * The calls to WORDSET_ResetSlot are carried by the `matched` class through
 * src/matched/unit_0201ED04.c; all six of its callers are inside this packet.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201F0F8.c  *       --addr 0x0201F0F8 --thumb
 */
void WORDSET_SetSlotFromMsgBF(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0xBF, entryIndex);
}

void WORDSET_SetSlotPokeData(struct WordSet *words, u32 slot, u32 trainerId)
{
    WORDSET_SetSlotFromMsgBF(words, slot, (u8)TPOKE_DATA_GetRecordField(trainerId, 1));
}

#if LANGUAGE != LANGUAGE_JAPANESE
void WORDSET_SetSlotFromMsg11B(struct WordSet *words, u32 slot, u32 entryIndex)
{
    if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
        WORDSET_SetSlotFromMessage(words, slot, 0x11B, entryIndex);
    } else {
        WORDSET_SetSlotFromMsgBF(words, slot, entryIndex);
    }
}
#endif

void WORDSET_SetSlotFromMsgBE(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0xBE, entryIndex);
}

void WORDSET_SetSlotFromMsgB4(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0xB4, entryIndex);
}

void WORDSET_SetSlotFromMsg37(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0x37, entryIndex);
}

void WORDSET_SetSlotFromMsg59(struct WordSet *words, u32 slot, u32 entryIndex)
{
    WORDSET_SetSlotFromMessage(words, slot, 0x59, entryIndex);
}

void WORDSET_SetSlotBoxName(struct WordSet *words, u32 slot, void *save, u32 boxIndex)
{
    BOX_SAVEDATA_GetBoxName(save, boxIndex, words->scratch);
    WORDSET_SetSlotText(words, slot, words->scratch, 0);
}

void WORDSET_SetSlotFromMsgA0(struct WordSet *words, u32 slot, s32 entryIndex)
{
    if (entryIndex >= 0x30) {
        entryIndex = 0;
    }
    WORDSET_SetSlotFromMessage(words, slot, 0xA0, entryIndex);
}

void WORDSET_SetSlotFromMsg2B(struct WordSet *words, u32 slot, u32 entryIndex)
{
    if (entryIndex > 8) {
        WORDSET_ResetSlot(words, slot);
        return;
    }
    WORDSET_SetSlotFromMessage(words, slot, 0x2B, entryIndex);
}

void WORDSET_SetSlotFromMsg00(struct WordSet *words, u32 slot, u8 entryIndex)
{
    if (entryIndex > 0x91) {
        WORDSET_ResetSlot(words, slot);
        return;
    }
    WORDSET_SetSlotFromMessage(words, slot, 0, entryIndex);
}

void WORDSET_SetSlotFromMsg38(struct WordSet *words, u32 slot, u32 entryIndex)
{
    if (entryIndex > 8) {
        WORDSET_ResetSlot(words, slot);
        return;
    }
    WORDSET_SetSlotFromMessage(words, slot, 0x38, entryIndex);
}

void WORDSET_SetSlotWeekday(struct WordSet *words, u32 slot, u32 weekday)
{
    struct MsgBank *bank = MSGDATA_CreateFromArchive(0, 3, (u16)0x1CD, (u16)words->heapId);

    WORDSET_ResetSlot(words, slot);
    if (weekday <= 6 && bank != 0) {
        MSGDATA_ReadString(bank, weekday + 0x2B, words->scratch);
        WORDSET_SetSlotText(words, slot, words->scratch, 0);
        MSGDATA_Delete(bank);
    }
}

#if LANGUAGE != LANGUAGE_JAPANESE && LANGUAGE != LANGUAGE_KOREAN
void WORDSET_SetSlotMonth(struct WordSet *words, u32 slot, u32 month)
{
    if (month < 1) {
        month = 1;
    } else if (month > 0xC) {
        month = 0xC;
    }
    WORDSET_SetSlotFromMessage(words, slot, 0x116, month - 1);
}
#endif

/*
 * wordset.c's message expander, 204 bytes.  It walks the source message a
 * halfword at a time and rewrites it into the destination buffer: an ordinary
 * character is copied straight through, a 0xF000 tag that is not a word
 * reference is copied verbatim halfword by halfword, and a word reference is
 * replaced by the stored word itself.
 *
 * The tag primitives it calls are the seven of src/matched/unit_0201D5C4.c:
 * PRINTSYS_GetTagChar is the 0xF000 marker, PRINTSYS_IsWordSlotTag says whether the tag is a
 * word reference, PRINTSYS_GetTagParam reads parameter 0 (the word index),
 * PRINTSYS_AppendTag writes a new tag, and PRINTSYS_SkipTag steps the cursor past a
 * tag.  The word table hangs off the object at +8 and its entries are 0xC
 * bytes: a flag at +4 and the word's own message at +8.  When the flag is set
 * the expansion is bracketed by two freshly built 0xBD tags, kinds 6 and 4,
 * whose single parameter is the word index and the constant 0x54.
 *
 * Three details cost time:
 *
 *   - **The entry pointer is a named local for the first tag write and the
 *     written-out expression for the second.**  `&tbl[i]` must be bound to a
 *     local, because the two `strh`s into the parameter buffer sit between the
 *     flag test and the first write, and the buffer has its address taken, so
 *     re-reading `words->slots` after them costs a reload the original does not
 *     have.  Binding it for the *second* write as well is four bytes too long
 *     the other way: the local would then be live across PRINTSYS_AppendTag and the
 *     index has to be spilled.  The original recomputes the address from the
 *     two callee-saved registers it already holds, which is what writing the
 *     expression out gives.
 *   - **The character copies are `*p++`, not `p[0]` then `p++`.**  With the
 *     increment spelled separately the compiler sinks it past the call and
 *     then folds the loop-bottom re-read into the copy's own load; the
 *     function is four bytes short and the bottom of the loop is wrong.
 *   - **`q` is declared before `p`.**  The two cursors are the only locals
 *     live across the inner loop, and declaring `p` first swaps r4 and r5
 *     throughout (docs/idioms/declaration-order-decides-which-register-a-local-gets.md).
 *
 * EXACT*: the two bytes after the epilogue are the unit's alignment padding
 * and 0x0201F31C, the next function, already carries a label.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/WORDSET_CopyTaggedText.c \
 *       --func WORDSET_CopyTaggedText --addr 0x0201F250 --cc 1.1p1 --thumb
 */
void WORDSET_CopyTaggedText(struct WordSet *words, struct Strbuf *dst, struct Strbuf *src)
{
    u16 tagParams[2];
    u32 terminator;
    u32 tagMarker;
    u16 *copyCursor;
    u16 *cursor;
    u32 slot;
    struct WordSlot *entry;
#if LANGUAGE == LANGUAGE_KOREAN
    u32 length;
    u32 josaCode;
    u16 lastChar;
    u16 josa;
#endif

    cursor = STRBUF_GetChars(src);
    STRBUF_Clear(dst);
    terminator = STRBUF_GetEosChar();
    tagMarker = PRINTSYS_GetTagChar();
    while (cursor[0] != terminator) {
        if (cursor[0] == tagMarker) {
            if (PRINTSYS_IsWordSlotTag(cursor) != 0) {
                slot = PRINTSYS_GetTagParam(cursor, 0);
                entry = &words->slots[slot];
                if (entry->tag.addsMarker != 0) {
#if LANGUAGE != LANGUAGE_JAPANESE
                    tagParams[1] = (u16)slot;
                    tagParams[0] = 0x54;
                    PRINTSYS_AppendTag(entry->text, 0xBD, 6, 1, &tagParams[1]);
                    PRINTSYS_AppendTag(words->slots[slot].text, 0xBD, 4, 1, &tagParams[0]);
#else
                    tagParams[0] = 0x54;
                    PRINTSYS_AppendTag(entry->text, 0xBD, 4, 1, &tagParams[0]);
#endif
                }
#if LANGUAGE == LANGUAGE_KOREAN
                length = STRBUF_GetLength(dst);
                WORDSET_AppendUnpackedString(dst, words->slots[slot].text);
                /* Parameter 1 of the tag asks for the particle that fits the word. */
                josaCode = PRINTSYS_GetTagParam(cursor, 1);
                if (words->slots[slot].tag.addsMarker != 0) {
                    josa = JOSA_SelectForDecoWord(words->slots[slot].tag.addsMarker, josaCode);
                } else {
                    if (WORDSET_IsStringEqual(STRBUF_GetChars(words->slots[slot].text),
                                              josaException_ko_02146E68.word)) {
                        lastChar = JOSA_EXCEPTION_READING;
                    } else {
                        lastChar = WORDSET_GetLastChar(dst, length - 1);
                    }
                    josa = JOSA_Select(lastChar, josaCode);
                }
                if (josaCode & JOSA_FLAG_APPEND_TAG) {
                    PRINTSYS_AppendTag(dst, 0xBD, 1, 0, 0);
                }
                if (josa != 0) {
                    STRBUF_AppendChar(dst, josa);
                }
#elif LANGUAGE != LANGUAGE_JAPANESE
                WORDSET_AppendUnpackedString(dst, words->slots[slot].text);
#else
                STRBUF_Append(dst, words->slots[slot].text);
#endif
                cursor = PRINTSYS_SkipTag(cursor);
            } else {
                copyCursor = cursor;
                cursor = PRINTSYS_SkipTag(cursor);
                while (copyCursor < cursor) {
                    STRBUF_AppendChar(dst, *copyCursor++);
                }
            }
        } else {
            STRBUF_AppendChar(dst, *cursor++);
        }
    }
}

/*
 * The wordset.c "clear every slot" walk and the one-line initialiser that
 * fills the file-scope template string at 0x020A7370.  That pointer is loaded
 * by WORDSET_SetSlotSpeciesName in src/matched/unit_0201ED04.c and by seven functions
 * outside this region, so the `literal` class has witnesses to spare.
 *
 * WORDSET_LoadSpeciesNameBank takes its heap id as a u16: the 4th argument of
 * MSGDATA_CreateFromArchive is a u16 and the original passes the incoming register
 * straight through with no `lsls`/`lsrs` truncation pair, which a u32
 * parameter would have cost.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201F31C.c  *       --addr 0x0201F31C --thumb
 */
void WORDSET_ClearAllSlots(struct WordSet *words)
{
    u32 slot;

    for (slot = 0; slot < words->slotCount; slot++) {
        STRBUF_Clear(words->slots[slot].text);
    }
}

void WORDSET_LoadSpeciesNameBank(u16 heapId)
{
    gSpeciesNameBank = MSGDATA_CreateFromArchive(0, 2, 0x46, heapId);
}

/*
 *           The three data pool words -- gDigitGlyphsFullWidth, gDigitGlyphsHalfWidth, gPowersOfTen -- have no
 *           witness outside 0201F35C..0201F41C: each address appears in exactly one
 *           literal pool image-wide, this function's own, so the 'literal' class has
 *           nothing to offer and no other matched entry names them. A second reader of
 *           any of the three tables would release this file to EXACT.
 */
void WORDSET_FormatNumber(struct Strbuf *text, s32 number, u32 topDigitIndex, u32 padMode, u32 isHalfWidth)
{
    u16 *digitGlyphs;
    u32 divisor;
    u32 digit;

    if (isHalfWidth == 0) {
        digitGlyphs = gDigitGlyphsFullWidth;
    } else {
        digitGlyphs = gDigitGlyphsHalfWidth;
    }
    STRBUF_Clear(text);

    if ((u16)(number < 0) != 0) {
        u32 glyph;
        s32 minusOne = ~0;
        number = minusOne * number;
        if (isHalfWidth == 0) {
            glyph = 0x30FC;
        } else {
            glyph = 0x2D;
        }
        STRBUF_AppendChar(text, (u16)glyph);
    }

    divisor = gPowersOfTen[topDigitIndex];
    while (divisor != 0) {
        digit = (u32)number / divisor;
        digit = (u16)digit;
        number = number - divisor * digit;
        if (digit >= 10) {
            digit = 10;
        }
        if (padMode == 2) {
            STRBUF_AppendChar(text, digitGlyphs[digit]);
        } else if (digit != 0 || divisor == 1) {
            padMode = 2;
            STRBUF_AppendChar(text, digitGlyphs[digit]);
        } else if (padMode == 1) {
            u32 glyph;
            if (isHalfWidth == 0) {
                glyph = 0x3000;
            } else {
                glyph = 0x20;
            }
            STRBUF_AppendChar(text, (u16)glyph);
        }
        divisor = divisor / 10;
    }
}

/*
 * Decimal number printer.  STRBUF_Clear(ctx) resets the glyph writer;
 * STRBUF_AppendChar(ctx, u16) emits one glyph; _u32_div_f is the mwccarm
 * integer-division helper (docs/idioms/runtime-helper-reloc.md).
 *
 * `flag` selects one of two glyph tables (0x0209E784 full-width,
 * 0x0209E758 half-width) and the matching minus / space glyphs
 * (0x30FC vs 0x2D, 0x3000 vs 0x20): this is the full-width/half-width
 * font pair, not a version-specific table.
 *
 * Two idioms carried the last four bytes: the negation is `~0 * n`, not
 * `-n` (which compiles to `rsbs`), and the remainder is `n - d * q`, not
 * `n - q * d` (docs/idioms/commutative-operand-order-names-the-temporary.md).
 *
 * Verified with:
 *   python tools/match.py one --src src/pending/WORDSET_FormatNumber.c \
 *       --func WORDSET_FormatNumber --addr 0x0201F35C --cc 1.1p1 --thumb
 */


/*
 * Two wide-string helpers.  WORDSET_CopyString is a bounded copy that always
 * terminates the destination; WORDSET_IsStringEqual is an equality test.  Both read
 * the terminator character from STRBUF_GetEosChar rather than from a constant,
 * and both hold it in a named local, which is what puts the call result in
 * the left slot of WORDSET_CopyString's `cmp r0, r1`
 * (docs/idioms/cmp-operand-order-names-the-temporary.md).
 *
 * The last store of WORDSET_CopyString is `*(dst + n - 1) = eos`, not
 * `dst[n - 1] = eos`.  The two are the same value and different code: the
 * subscript form folds the subtraction into the index and scales once
 * (`subs`/`lsls`/`strh` with a register offset), while the pointer form
 * scales `n`, adds it to the base and then subtracts the element size
 * (`lsls`/`adds`/`subs #2`/`strh`).  Seven bytes, and nothing else in the
 * function moves; see
 * docs/idioms/pointer-minus-one-scales-before-the-subtraction.md.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201F41C.c  *       --addr 0x0201F41C --thumb
 */
void WORDSET_CopyString(const u16 *src, u16 *dst, u32 maxLength)
{
    u16 terminator = STRBUF_GetEosChar();
    u32 index;

    for (index = 0; index < maxLength; index++) {
        dst[index] = src[index];
        if (terminator == src[index]) {
            break;
        }
    }
    *(dst + maxLength - 1) = terminator;
}

u32 WORDSET_IsStringEqual(const u16 *left, const u16 *right)
{
    u16 terminator = STRBUF_GetEosChar();

    while (*left != terminator) {
        if (*left != *right) {
            return 0;
        }
        left++;
        right++;
    }
#if LANGUAGE != LANGUAGE_JAPANESE
    if (*right != terminator) {
        return 0;
    }
#endif
    return 1;
}

/*
 * "Is this string a packed nine-bit run", the predicate WORDSET_AppendUnpackedString tests
 * before unpacking.  A non-empty string whose first character is 0xF100 is
 * one; the marker is materialised as `movs r0, #0xF1` / `lsls r0, #8` rather
 * than from a pool word, so it is a plain constant.
 *
 * The two tests share one `movs r0, #0; pop` exit and neither jumps over an
 * inline epilogue, which is the single-conjunction shape of
 * docs/idioms/guard-chain-sharing-one-exit-block-is-a-single-conjunction.md:
 * written as two separate early returns the function grows a second epilogue.
 *
 * This is its own file rather than part of src/pending/WORDSET_AppendUnpackedString.c
 * because WORDSET_AppendUnpackedString holds the only call to it in the image.  Matched
 * apart, that call is an ordinary `label` witness from outside this range,
 * and the `matched` class then carries the site in WORDSET_AppendUnpackedString itself.
 *
 * Addresses are Black-image addresses.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_0201F47C.c \
 *       --addr 0x0201F47C --thumb
 */
#if LANGUAGE != LANGUAGE_JAPANESE
#if LANGUAGE == LANGUAGE_KOREAN
/* The last character from position start on, tags skipped. */
u16 WORDSET_GetLastChar(struct Strbuf *text, u32 start)
{
    u16 *cursor = STRBUF_GetChars(text);
    u16 terminator = STRBUF_GetEosChar();
    u32 tagMarker = PRINTSYS_GetTagChar();
    u16 last = terminator;
    u16 ch;

    cursor += start;
    ch = *cursor++;
    while (terminator != ch) {
        if (ch == tagMarker) {
            cursor = PRINTSYS_SkipTag(cursor - 1);
        } else {
            last = ch;
        }
        ch = *cursor++;
    }
    return last;
}
#endif

u32 WORDSET_IsPackedString(struct Strbuf *text)
{
    if (STRBUF_GetLength(text) != 0 && *STRBUF_GetChars(text) == 0xF100) {
        return 1;
    }
    return 0;
}

/*
 * Parked: byte correct, capped at MATCH by the evidence rather than by the C.
 *
 * The nine-bit unpacker.  A string whose first character is 0xF100
 * (WORDSET_IsPackedString, src/matched/unit_0201F47C.c) carries its text as a run of
 * nine-bit codes packed into the halfwords after the marker; this walks them
 * and appends one character at a time to the destination.  0x1FF is the
 * terminator as well as the field mask, codes 0x100..0x131 are translated
 * through a 16-bit table and anything at or above 0x132 becomes 0x3F, '?'.
 *
 * Every concrete byte is reproduced.  The one unresolved relocation is the
 * table address 0x0209E864, and the pool word inside this function is the
 * only word in the image that holds it, so the `literal` class discards its
 * only witness and no cut helps.  Expressing the address as an offset from
 * WORDSET_FormatNumber's nearby table would resolve it, but that is a claim that the
 * two are one object and the image does not say so.
 *
 * Three details cost time and are worth keeping:
 *
 *  - the bit cursor is signed.  `cmp r5, #0x10` / `blt` is a signed compare
 *    even though the value is never negative, so the local is `s32`; `u32`
 *    gives `blo` and one wrong byte.
 *  - the two range limits and the table bias live in a local aggregate, not
 *    in scalars.  Each of the two limits is stored twice, once as 0x1FF and
 *    once as 0x1FF - 0xCD, because mwccarm's value numbering follows a scalar
 *    local but stops at a member of an aggregate; written as scalars the
 *    constants fold and six instructions disappear.  That is
 *    docs/idioms/a-guard-on-a-struct-member-survives-constant-folding.md seen
 *    from the assignment side rather than the test side.
 *  - the unpacking loop is the fall-through arm and the plain-string copy is
 *    the `else`.  Written as an early return for the plain case the copy is
 *    emitted first and every branch in the function moves
 *    (docs/idioms/the-fall-through-arm-is-the-source-order.md).
 *
 * Verified with:
 *   python tools/match.py tu --src src/pending/WORDSET_AppendUnpackedString.c  *       --addr 0x0201F4A0 --thumb
 */
void WORDSET_AppendUnpackedString(struct Strbuf *dst, struct Strbuf *src)
{
    u32 codeMask = 0x1FF;
    struct PackedLimits limits;
    const u16 *cursor;
    s32 bitPos;
    u16 code;

    if (WORDSET_IsPackedString(src) != 0) {
        cursor = STRBUF_GetChars(src) + 1;
        limits.tableEndCode = codeMask;
        limits.tableEndCode -= 0xCD;
        limits.invalidFromCode = codeMask;
        limits.invalidFromCode -= 0xCD;
        limits.tableByteBias = codeMask + 1;
        bitPos = 0;
        for (;;) {
            code = (*cursor >> bitPos) & codeMask;
            bitPos += 9;
            if (bitPos >= 16) {
                cursor++;
                bitPos -= 16;
                if (bitPos != 0) {
                    code |= (*cursor << (9 - bitPos)) & codeMask;
                }
            }
            if (code == codeMask) {
                return;
            }
            if (code >= 0x100 && code < limits.tableEndCode) {
                code = *(const u16 *)((const u8 *)&gPackedCharTable[code]
                                      - limits.tableByteBias);
            } else if (code >= limits.invalidFromCode) {
                code = 0x3F;
            }
            STRBUF_AppendChar(dst, code);
        }
    } else {
        STRBUF_Append(dst, src);
    }
}
#endif
