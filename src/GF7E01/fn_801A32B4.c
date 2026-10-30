#include "types.h"

typedef struct {
    s8 unk0;
    s8 pad[0xBF];
} Obj;

extern Obj lbl_8034AEB4[];

void fn_801A3310(void*);

void fn_801A32B4(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (lbl_8034AEB4[i].unk0 == 1) {
            fn_801A3310(&lbl_8034AEB4[i]);
        }
    }
}
