#include "types.h"

typedef struct {
    s8 unk0;
    s8 pad[0x43];
} Obj;

extern Obj lbl_80359130[];

void fn_801A66B8(void*);

void fn_801A665C(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (lbl_80359130[i].unk0 == 1) {
            fn_801A66B8(&lbl_80359130[i]);
        }
    }
}
