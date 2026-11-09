#include "types.h"

typedef struct P_8018D130 {
    u8 pad[0xC];
    s32 f_00C;
} P_8018D130;

typedef struct E_8018D130 {
    s32 f_000;
    s32 f_004;
    P_8018D130 *f_008;
} E_8018D130;

extern E_8018D130 lbl_80327A60[];
extern s16 lbl_80326960[];
extern s32 lbl_80385A54;
extern u8 lbl_80216058[];
extern void fn_8018CE8C(s32, s32, ...);

s32 fn_8018D130(void *arg0) {
    s32 i;
    s32 v;
    E_8018D130 *p = &lbl_80327A60[0x7F];

    for (i = 0x7F; i >= 0; i--) {
        if (p->f_000 != -1) {
            v = lbl_80385A54 - lbl_80327A60[i].f_008->f_00C;
            lbl_80385A54 = v;
            fn_8018CE8C((s32)lbl_80216058, v);
            lbl_80327A60[i].f_000 = -1;
            lbl_80327A60[i].f_004 = 0;
            lbl_80327A60[i].f_008 = NULL;
            lbl_80326960[i] = 0;
            break;
        }
        p--;
    }
    if (i == -1) {
        return 0x8000001B;
    }
    return 0;
}
