#include "types.h"

extern u8 lbl_802173D8[];
extern f64 lbl_802173A0;
extern s32 lbl_8034AEB0;
extern s32 lbl_80350B18;
extern s32 lbl_80350B60;

extern void fn_8019EA08(void *);
extern void fn_8019DBD0(void);
extern void fn_8019DBB0(void);
extern void fn_801A55EC(s32, s32);
extern void fn_801A2934(s32, s32 *, s32 *);
extern u32 fn_801EFB1C(f32);

void fn_801A2408(s32 arg0, s32 arg1, f32 farg0) {
    s32 spC;
    s32 sp8;
    s32 temp;
    s32 temp_r30;

    if (arg0 == 0) {
        fn_8019EA08(lbl_802173D8);
        return;
    }
    temp_r30 = *(s8 *)(arg0 + 1);
    if (arg1 != *(s8 *)(arg0 + 0x72)) {
        fn_8019DBD0();
        *(u8 *)(arg0 + 0x72) = (u8)arg1;
        if (temp_r30 == 3 || temp_r30 == 4) {
            if (arg1 == 1) {
                fn_801A55EC(*(s32 *)(arg0 + 0xC), 0);
            } else {
                fn_801A55EC(*(s32 *)(arg0 + 0xC), 1);
                *(s32 *)(arg0 + 0xA0) = lbl_8034AEB0;
            }
            temp = lbl_80350B18;
            lbl_80350B18 = 0;
            fn_801A2934(arg0, &spC, &sp8);
            lbl_80350B18 = temp;
            *(u32 *)(arg0 + 0x9C) = fn_801EFB1C((f32)lbl_80350B60 * ((f32)spC / (f32)sp8));
        }
        fn_8019DBB0();
    }
}
