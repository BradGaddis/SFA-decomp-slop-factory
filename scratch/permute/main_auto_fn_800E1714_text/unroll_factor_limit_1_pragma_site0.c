#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2918;
extern const f32 lbl_803861BC;
extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern s32 lbl_803861E0;
extern s32 lbl_803861E4;
extern const f32 lbl_803894F0;

extern u32 fn_800DFEBC(void *, f32);
extern u32 fn_800D38E4(void *);
extern u32 fn_800D85B8(u32, u8 *, u8 *, u32, f32);

u8 fn_800E1714(u8 *arg0) {
    f32 f = lbl_803861BC;
    u32 ret;
    u32 flag;
    s32 i;
    s32 o4;
    s32 o8;
    s32 t;
    u8 *p8;
    void *save8;
    s32 save0;
    s32 save4;
    u8 *list;

    if (arg0[4] & 8) {
        f = *(f32 *) arg0;
        *(f32 *) arg0 = lbl_803894F0;
    }
    ret = fn_800DFEBC(arg0, f);
    if (fn_800D38E4(lbl_803861D8) != 0) {
        flag = 0;
    } else {
        flag = 0;
        i = flag;
        o8 = flag;
        o4 = flag;
        p8 = arg0 + 8;
        for (; i < *(u8 *) ((u8 *) lbl_803861DC + 0x44); i++) {
            list = lbl_803861DC;
            save8 = lbl_803861D8;
            save0 = lbl_803861E0;
            save4 = lbl_803861E4;
            t = *(u8 *) ((u8 *) list + 0x54) + o8;
            if (fn_800D85B8(*(u32 *) ((u8 *) list + 0x38 + o4), arg0 + t, p8,
                            (u32) &lbl_802D2918, f) != 0) {
                flag = 1;
            }
            lbl_803861DC = list;
            o4 += 4;
            o8 += 8;
            lbl_803861E4 = save4;
            lbl_803861D8 = save8;
            lbl_803861E0 = save0;
        }
    }
    if (arg0[4] & 8) {
        *(volatile u8 *) (arg0 + 4) &= ~8;
    }
    return (u8) ((ret != 0) || (flag != 0));
}
