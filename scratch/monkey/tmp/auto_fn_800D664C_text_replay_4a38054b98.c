#include "types.h"
extern u32 fn_800D6B48();
extern u32 unksp3D;

__declspec(section ".data") extern M2C_UNK lbl_80213C68;
__declspec(section ".data") extern M2C_UNK lbl_8025ACA0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
__declspec(section ".data") extern M2C_UNK lbl_802D28C0;
__declspec(section ".data") extern M2C_UNK lbl_802D452C;
extern M2C_UNK lbl_80386168;
extern const f32 lbl_8038946C;
extern const f32 lbl_80389470;
extern const f32 lbl_803894B0;

extern M2C_UNK fn_800D6B44;
extern M2C_UNK fn_800D6B24;
extern M2C_UNK fn_800D6B04;
u32 fn_800D664C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    s32 *temp_r4;
    s32 *var_r5;
    s32 *var_r6;
    s32 *var_r6_2;
    s32 temp_r6;
    s32 var_r10;
    s32 var_r28;
    u16 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    void **temp_r3;
    void *temp_r30;
    u8 *var_r31;
    void *var_r4;
    void *var_r7;

    M2C_FIELD(arg0, u32 *, 0x38) = arg1;
    M2C_FIELD(arg0, void (**)(), 0x20) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_800D6B48)))))))))))))))))))))))))))))))))));
    M2C_FIELD(arg0, void (**)(), 0x24) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800D6B44))))))))))))));
    M2C_FIELD(arg0, void (**)(), 0x2C) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800D6B24)))))))))))))));
    M2C_FIELD(arg0, void (**)(), 0x28) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) (fn_800D6B04)))))))))))))));
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
    var_r10 = -1;
    M2C_FIELD(arg0, s8 *, 4) = 0xB;
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (arg4 != 0);
    M2C_FIELD(arg0, s8 *, 0x46) = 0;
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80389470;
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80389470;
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_803894B0;
    M2C_FIELD(arg0, s8 *, 0x49) = 0;
    M2C_FIELD(arg0, s16 *, 0x4A) = 0;
    M2C_FIELD(arg0, s8 *, 0x4C) = 0xFF;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0x64;
    M2C_FIELD(arg0, s8 *, 0x1A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A4) = 0;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) lbl_80389470;
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, u32 *, 0x3C) = arg2;
    M2C_FIELD(arg0, u32 *, 0x40) = arg3;
    M2C_FIELD(arg0, s16 *, 0x156) = -1;
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, s32 **, 0x1AC) = NULL;
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x1AC);
    if (temp_r4 != NULL) {
        var_r10 = *temp_r4;
    }
    M2C_FIELD(arg0, s32 *, 0x1B0) = var_r10;
    var_r6 = NULL;
    M2C_FIELD(arg0, s8 *, 0x1AB) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0xE0) = &lbl_8025ACA0;
    M2C_FIELD(arg0, M2C_UNK **, 0xE4) = &lbl_802D28C0;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_80389470;
    M2C_FIELD(arg0, void **, 0x6C) = (int *) ((void *) ((u8 *)&lbl_80213C68 + 0x24));
    temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 4);
    if (temp_r0 != 0) {
        var_r6 = (int *) (arg0 + temp_r0 + 0x6C);
    }
    var_r5 = NULL;
    *var_r6 = (int) ((int *) (0));
    temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 5);
    if (temp_r0_2 != 0) {
        var_r5 = (int *) (arg0 + temp_r0_2 + 0x6C);
    }
    var_r6_2 = NULL;
    *var_r5 = (int) ((int *) (0));
    temp_r0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 6);
    if (temp_r0_3 != 0) {
        var_r6_2 = (int *) (arg0 + temp_r0_3 + 0x6C);
    }
    var_r4 = NULL;
    *var_r6_2 = (int) ((void *) (0));
    temp_r0_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 9);
    if (temp_r0_4 != 0) {
        var_r4 = (void *) (arg0 + temp_r0_4 + 0x6C);
    }
    M2C_STRUCT_COPY(var_r4, &(void *) lbl_802D270C, 0x30);
    temp_r0_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7);
    if (temp_r0_5 != 0) {
        var_r7 = (void *) (arg0 + temp_r0_5 + 0x6C);
    } else {
        var_r7 = NULL;
    }
    M2C_FIELD(var_r7, s32 *, 0) = (s32) M2C_FIELD(var_r4, s32 *, 0);
    M2C_FIELD(var_r7, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
    M2C_STRUCT_COPY(var_r7, var_r4, 0x28);
    if (&lbl_802D2700 == NULL) {
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFFFD);
    } else {
        M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) | 2);
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    }
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x10C);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_8038946C;
    M2C_FIELD(arg0, s16 *, 0x150) = (s16) M2C_FIELD(&lbl_80386168, s16 *, 0);
    M2C_FIELD(arg0, s16 *, 0x152) = (s16) M2C_FIELD(&lbl_80386168, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) M2C_FIELD(&lbl_80386168, s16 *, 4);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
    M2C_FIELD(arg0, s8 *, 0x158) = 0;
    var_r31 = *M2C_FIELD(arg0, u32 *, 0x38);
    temp_r30 = (u8 *)&lbl_802D452C + ((M2C_FIELD(var_r31, u16 *, 0) - 0x29D) * 0x54);
    M2C_FIELD(arg0, u16 *, 0x1D4) = (u16) M2C_FIELD(temp_r30, s32 *, 0);
    M2C_FIELD(arg0, u8 *, 0x1D6) = (u8) M2C_FIELD(var_r31, u8 *, 3);
    M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) (arg0 + 0x1DC);
    var_r3 = M2C_FIELD(arg0, u16 *, 0x1D4);
    if ((u32) (var_r3 * M2C_FIELD(arg0, u8 *, 0x1D6)) > 0x210U) {
        var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
        if (var_r3 != 0) {
            M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) (var_r3 + 0x38);
        } else {
            M2C_FIELD(arg0, u8 *, 0x1D6) = 0U;
        }
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1D6) != 0) {
        var_r28 = 0;
loop_23:
        if (var_r28 < (s32) M2C_FIELD(arg0, u8 *, 0x1D6)) {
            temp_r6 = M2C_FIELD(temp_r30, s32 *, 4);
            *(M2C_FIELD(arg0, s32 *, 0x1D8) + (M2C_FIELD(arg0, u16 *, 0x1D4) M2C_FIELD(var_r28, M2C_UNK *, 0))) = temp_r6;
            temp_r3 = (void **) (M2C_FIELD(arg0, s32 *, 0x1D8) + (M2C_FIELD(arg0, u16 *, 0x1D4) * var_r28));
            var_r3 = M2C_FIELD(*temp_r3, u16 (**)(void **, u32, void *, s32), 8)(temp_r3, arg0, var_r31 + 4, temp_r6);
            var_r31 += 8;
            var_r28 += 1;
            goto loop_23;
        }
    }
    return (u32) var_r3;
}
