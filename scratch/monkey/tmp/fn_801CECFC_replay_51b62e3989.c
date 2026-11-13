#include "types.h"

extern u32 fn_801AA4F8();
extern void fn_801DF584(u8 *p, u32 a, u32 b);
extern void fn_801B0C68(u8 *p, const void *a, u32 b);
extern void fn_801DB128(u8 *p);
extern void fn_801CDC98(u8 *p);
extern s32 fn_801DB734(u8 *p, u32 a);
extern void fn_801D87CC();
extern void fn_801CE9D8();

__declspec(section ".data") extern M2C_UNK lbl_8021A3C0;
__declspec(section ".data") extern M2C_UNK lbl_8021A538;
__declspec(section ".data") extern M2C_UNK lbl_8036C3D8;

u32 fn_801CECFC(u32 arg0) {
    u8 *base = (u8 *) &lbl_8036C3D8;
    u8 *p;
    s32 r;
    s32 var_r0;

    *(s32 *) (base + 0x0) = 0x3598;
    *(M2C_UNK **) (base + 0xC) = &lbl_8021A3C0;
    p = base + 0x10;
    fn_801AA4F8();
    fn_801DF584(p, 0U, 0x89U);
    fn_801B0C68(p, &lbl_8021A538, 0x190U);
    *(u32 *) (p + 0x190) = *(u32 *) arg0;
    *(u32 *) (p + 0x194) = M2C_FIELD(arg0, u32 *, 4);
    *(s32 *) (p + 0x198) = 0;
    *(s32 *) (p + 0x19C) = 0;
    *(s32 *) (p + 0x1A0) = 0;
    *(s32 *) (p + 0x1A4) = 0;
    *(s32 *) (p + 0x1A8) = 0;
    *(s32 *) (p + 0x1AC) = 0;
    fn_801DB128(p + 0x1B0);
    fn_801CDC98(p + 0x1BC);
    *(s32 *) (p + 0x1FC) = 0;
    *(s32 *) (p + 0x200) = 0;
    *(s32 *) (p + 0x204) = 0;
    *(s32 *) (p + 0x208) = 0;
    *(s32 *) (p + 0x20C) = 0;
    *(s32 *) (p + 0x210) = 0;
    *(s32 *) (p + 0x214) = 0;
    *(s32 *) (p + 0x218) = 0;
    *(s32 *) (p + 0x21C) = 0;
    *(s32 *) (p + 0x220) = 0;
    r = fn_801DB734(p + 0x1C0, *(u32 *) arg0);
    var_r0 = 0;
    if (r != 0) {
        var_r0 = r;
    }
    if (var_r0 == 0) {
        fn_801D87CC();
        fn_801CE9D8();
        return 0U;
    }
    return (u32) var_r0;
}
