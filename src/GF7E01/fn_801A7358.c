#include "types.h"

typedef struct {
    void (*fn)(void);
} Obj;

typedef struct {
    Obj *obj;
    u8 pad[0xC];
} Entry;

extern Entry lbl_803596BC[0x20];

void fn_801A7358(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        Obj *o = lbl_803596BC[i].obj;

        if (o != NULL && o->fn != NULL) {
            o->fn();
        }
    }
}
