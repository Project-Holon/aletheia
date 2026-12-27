#ifndef GAME_ARM9_SAVE_EVENT_H
#define GAME_ARM9_SAVE_EVENT_H

/* BEGIN mkheaders: generated region, rewritten by tools/mkheaders.py, keep hand-written code outside it */
/* Public functions of save_event.c, prototypes copied from their definitions. */

struct MyStatus;
struct BoxPokemon;
struct PokemonParam;

#include "../types.h"

void SAVE_EVENT_Write(struct PokemonParam *mon, u32 mode, const struct MyStatus *record, u32 eventId, u16 index);
void SAVE_EVENT_WriteMode(struct BoxPokemon *mon, u32 mode, const struct MyStatus *record, u32 eventId, u32 index);
void SAVE_EVENT_SetMetDateToday(struct BoxPokemon *mon);
void SAVE_EVENT_WriteWithDate(struct BoxPokemon *mon, u32 eventId, u32 year, u32 month, u32 day);
void SAVE_EVENT_ClearVariant(struct BoxPokemon *mon, u32 variant);
void SAVE_EVENT_WriteEventIdWithDate(struct BoxPokemon *mon, u32 eventId, u32 variant);
void SAVE_EVENT_SetPlaceAndDate(struct BoxPokemon *mon, u32 eventId, u32 year, u32 month, u32 day, u32 variant);
void SAVE_EVENT_CopyVariant(struct BoxPokemon *mon, u32 variant);
void SAVE_EVENT_SetOriginalTrainer(struct BoxPokemon *mon, const struct MyStatus *record, u32 index);
void SAVE_EVENT_SetMetLevel(struct BoxPokemon *mon);
void SAVE_EVENT_SetOriginGame(struct BoxPokemon *mon);
int SAVE_EVENT_IsStageDone(struct PokemonParam *mon, int stage);
int SAVE_EVENT_IsEventPokemon(struct BoxPokemon *mon, int stage);
void SAVE_EVENT_CommitStage(struct PokemonParam *mon, u32 stage);
void SAVE_EVENT_AdvanceStage(struct BoxPokemon *mon, u32 stage);
/* END mkheaders: generated region */

#endif
