#include "types.h"

typedef struct {
    s8 unk0;
    s8 pad[0x2F7];
} Obj;

extern Obj lbl_8034E448[];

void fn_8019EDD0(void*);

void fn_8019ED74(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_8034E448[i].unk0 == 1) {
            fn_8019EDD0(&lbl_8034E448[i]);
        }
    }
}
