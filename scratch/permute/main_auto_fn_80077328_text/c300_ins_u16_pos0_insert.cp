#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800FE368(M2C_UNK);
extern "C" M2C_UNK fn_800FE404(M2C_UNK);
extern "C" M2C_UNK fn_800FE768(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FE798(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80102D08(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80108974(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8010B150(void *, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" M2C_UNK lbl_803853C8;
extern "C" const f32 lbl_80388180;
extern "C" const f32 lbl_80388184;

extern "C" void fn_80077328(u32 arg0) {
    u16 s0;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    u8 temp_r3;
    void *temp_r4;
    s32 phi_r3;

    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) != 0) {
        M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), u8 *, 0xA) = (u8) M2C_FIELD(arg0, u8 *, 0x200);
        M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 8) = (s16) M2C_FIELD((arg0 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 2)), s16 *, 0x21A);
        M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0xE9);
        if ((s32) M2C_FIELD(arg0, u8 *, 0x1FE) == 0x18) {
            M2C_FIELD(((u8 *)&lbl_802A2D20 + ((M2C_FIELD(arg0, u8 *, 0x1FB) * 0x10) & 0x30)), s16 *, 0x28) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_80108974((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), arg0 + 0x13C, M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8));
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x11B);
    if ((s8) temp_r3 > 0) {
        fn_800FE404((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA));
    } else if ((s8) temp_r3 < 0) {
        fn_800FE368((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA));
    }
    if (((u32) M2C_FIELD(arg0, u32 *, 0x130) != 0U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
        sp8 = M2C_FIELD(arg0, f32 *, 0x13C);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x140);
        spC = temp_f1;
        sp10 = M2C_FIELD(arg0, f32 *, 0x144);
        spC = temp_f1 + lbl_80388180;
        fn_8010B150(&sp8, (M2C_UNK)((s32) (s8) *((u8 *)&lbl_803853C8 + (s8) M2C_FIELD(arg0, u8 *, 0x1FB))) );
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x130) != 0U) {
            phi_r3 = (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FB);
        } else {
            phi_r3 = (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA);
        }
        fn_800FE798(phi_r3, M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    } else {
        fn_800FE768((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), M2C_ERROR(/* Read from unset register $r4 */));
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0x100);
    if ((temp_r4 != NULL) && (((s8) M2C_FIELD(arg0, u8 *, 0x1FE) == 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2))) {
        M2C_FIELD(arg0, s16 *, 0xDE) = (s16) M2C_FIELD(temp_r4, s16 *, 0xDE);
        M2C_FIELD(arg0, u16 *, 0xEA) = (u16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u16 *, 0xEA);
        M2C_FIELD(arg0, u16 *, 0xEC) = (u16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), u16 *, 0xEC);
    } else {
        M2C_FIELD(arg0, u16 *, 0xEA) = 0U;
    }
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x18) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s16 *, 0x1A) = (s16) M2C_FIELD(arg0, s16 *, 0xE0);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), u16 *, 0x1C) = (u16) M2C_FIELD(arg0, u16 *, 0xEA);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), u16 *, 0x1E) = (u16) M2C_FIELD(arg0, u16 *, 0xEC);
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), f32 *, 0x20) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0xEE) * lbl_80388184);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A0) == 0) {
        fn_80102D08((s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), (s32) M2C_FIELD(arg0, s16 *, 0x1E8));
    }
}
