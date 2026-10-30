#include "types.h"

typedef struct {
    s8 unk0;
    char pad[0xA7];
} Obj;

extern Obj lbl_8034BABC[];

void fn_80198260(void*);

void fn_80198204(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (lbl_8034BABC[i].unk0 == 1) {
            fn_80198260(&lbl_8034BABC[i]);
        }
    }
}
