#include "types.h"

typedef struct {
    u8 pad0[0x364];
    s32 f364;
    s32 f368;
    s32 f36C;
    s32 f370;
    s32 f374;
    s32 f378;
    s8 f37C;
    u8 pad1[3];
    s32 f380;
    s32 f384;
} State;

extern u8 lbl_20_bss_18[];

void fn_20_7BE0(void) {
    State *s = (State *) lbl_20_bss_18;
    s32 old = s->f384;
    s->f384 = old + (s16) s->f37C * 2;
    if (s->f384 > 0x7F) {
        s->f384 = 0x7F;
    }
    if (s->f384 < 0) {
        s->f384 = 0;
    }
    s->f380 += s->f384 - old;
    s->f37C = 0;
}

__declspec(section ".text") static const u8 pad[28] = {0};
