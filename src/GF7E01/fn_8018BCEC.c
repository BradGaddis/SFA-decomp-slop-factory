#include "types.h"

extern u8 lbl_80301C48[];
extern u32 lbl_80301848[];
extern u8 lbl_80215F44[];
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern void fn_8018CE8C(s32, ...);
extern void fn_80192BD4(void *);
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);

typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 ids[120];
} SndGroup;

void fn_8018BCEC(u8 *arg0) {
    s32 idx = *(s32 *)(arg0 + 0x14);
    s32 saved;
    s32 g;
    s32 k;
    s32 n;

    saved = OSDisableInterrupts();
    if (lbl_80301848[idx] != 0) {
        fn_80192BD4((void *)lbl_80301848[idx]);
        lbl_80301848[idx] = 0;
        *(s32 *)((u8 *)&lbl_802FD048 + idx * 0x48 + 0x2C) = 0;
        for (g = 0; g < 0x20; g++) {
            SndGroup *grp = &((SndGroup *)lbl_80301C48)[g];
            n = grp->count;
            for (k = 0; k < n; k++) {
                if (grp->ids[k] == idx) {
                    grp->unk4 = grp->unk4 - 1;
                    grp->ids[k] = -1;
                    grp->ids[k + 60] = -1;
                    break;
                }
            }
        }
    }
    OSRestoreInterrupts(saved);
    fn_8018CE8C((s32)lbl_80215F44, arg0, *(s32 *)(arg0 + 0x14));
}
