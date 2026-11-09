#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern u8 lbl_80301C48[];
extern u8 lbl_80215F08[];
extern void fn_8018CE8C(s32, ...);

typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 ids[120];
} SndGroup;

s32 fn_8018AA20(void) {
    u8 *ents = (u8 *)&lbl_802FD048;
    s32 g;
    s32 k;
    s32 n;
    s32 id;

    for (g = 0; g < 0x20; g++) {
        n = ((SndGroup *)lbl_80301C48)[g].count;
        for (k = 0; k < n; k++) {
            id = ((SndGroup *)lbl_80301C48)[g].ids[k];
            if (id != -1) {
                s32 off = id * 0x48;
                *((u8 *)&lbl_802FD048 + off) = 4;
                *(f32 *)(ents + off + 0x1C) = *(f32 *)(ents + off + 0x14);
            }
        }
    }
    fn_8018CE8C((s32)lbl_80215F08);
    return 0;
}
