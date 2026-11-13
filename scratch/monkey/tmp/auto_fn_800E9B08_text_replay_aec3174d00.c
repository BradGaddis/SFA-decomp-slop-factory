#include "types.h"
extern u32 fn_800E9D04();

__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_80214F58;
extern const f32 lbl_80389708;
extern const f32 lbl_8038972C;
extern const f32 lbl_80389770;

extern M2C_UNK M2C_ERROR();
void fn_800E9B08(u32 arg0) {
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    s32 sp24;
    s32 sp20;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 var_r3;
    u8 var_r0;

    u32 sp3A;
    u32 sp3C;
    u32 sp40;
    u32 sp44;
    M2C_FIELD(arg0, void (**)(), 0x20) = (void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...)) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_800E9D04))))))))))))))))))))))))))))))))))));
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(M2C_ERROR, M2C_UNK *, 0)(/* Read from unset register $r4 */);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r4 */), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r4 */), f32 *, 8);
    M2C_FIELD(arg0, f64 *, 0x40) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0);
    M2C_FIELD(arg0, f64 *, 0x48) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 8);
    M2C_FIELD(arg0, f64 *, 0x50) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x10);
    M2C_FIELD(arg0, f64 *, 0x58) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x18);
    M2C_FIELD(arg0, f64 *, 0x60) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x20);
    M2C_FIELD(arg0, f64 *, 0x68) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x28);
    M2C_FIELD(arg0, f64 *, 0x70) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x30);
    M2C_FIELD(arg0, f64 *, 0x78) = (f64) M2C_FIELD(&lbl_80212980, f64 *, 0x38);
    M2C_FIELD(arg0, f64 *, 0x70) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f64 *, 0x78) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_80389708;
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_80389708;
    sp28 = M2C_FIELD(&lbl_80214F58, f32 *, 0);
    sp2C = M2C_FIELD(&lbl_80214F58, f32 *, 4);
    sp30 = M2C_FIELD(&lbl_80214F58, f32 *, 8);
    sp28 = M2C_FIELD(arg0, f32 *, 0x80);
    sp2C = M2C_FIELD(arg0, f32 *, 0x84);
    sp30 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0xC8) = M2C_BITWISE(f32, fn_80066520((u32) &sp28, (u32) &sp34, 0U, 0x7FFU, temp_f1));
    var_r0 = 0;
    if ((sp3A == 4) || (sp3A == 5)) {
        var_r0 = 1;
    }
    var_r3 = 0x17C;
    if (var_r0 != 0) {
        var_r3 = 0x17D;
    }
    M2C_FIELD(arg0, s32 *, 0x104) = var_r3;
    M2C_FIELD(arg0, f32 *, 0xCC) = sp3C;
    M2C_FIELD(arg0, f32 *, 0xD0) = sp40;
    M2C_FIELD(arg0, f32 *, 0xD4) = sp44;
    M2C_FIELD(arg0, u32 *, 0xD8) = arg0;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0x7F0;
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_80389770;
    M2C_FIELD(arg0, s16 *, 0x100) = 0xA8;
    M2C_FIELD(arg0, s8 *, 0x102) = 6;
    sp20 = 0;
    sp24 = -1;
    fn_800D335C((u32) &sp18, (u32) &sp20, arg0, 0x17BU, 0U, 0U, 0U, 1U, lbl_8038972C);
    sp10 = sp20;
    sp14 = sp24;
    fn_800D2EF8(&sp10, arg0 + 0x40);
    sp8 = sp20;
    spC = sp24;
    fn_800D32DC(&sp8, 1, sp20, M2C_ERROR(/* Read from unset register $r6 */));
}
