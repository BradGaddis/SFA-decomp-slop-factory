#include "types.h"

typedef struct {
    u32 unk0;
    u8 pad[0xA03C];
} Unk8019;

extern Unk8019 lbl_80336E20[2];
extern void fn_80197918(void *);

void fn_801978C0(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        lbl_80336E20[i].unk0 = i;
        fn_80197918((void *)&lbl_80336E20[i]);
    }
}
