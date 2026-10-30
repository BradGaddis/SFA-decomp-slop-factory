#include "types.h"

typedef struct {
    u8 pad0[0x364];
    u32 f364;
    u32 f368;
    u32 f36C;
    u32 f370;
} State;

extern u8 lbl_19_bss_18[];
extern s32 lbl_19_data_B738;

void fn_19_8C40(void) {
    State *s = (State *) lbl_19_bss_18;
    if (s->f36C != 0) {
        s->f36C--;
    }
    if (s->f36C == 0) {
        s->f364 = 1;
        s->f36C = lbl_19_data_B738;
    }
    if (s->f364 == 0) {
        return;
    }
    if (s->f370 != 0) {
        s->f370--;
    }
    if (s->f370 != 0) {
        return;
    }
    s->f368 = 1;
    s->f370 = 4;
}

__declspec(section ".text") static const u8 pad[4] = {0};
