#include "types.h"

extern u8 *lbl_80386070;
extern f32 lbl_80388F80;

void fn_8015CD34(void);
void fn_8015CD98(void);
void fn_8015D25C(void *);
s32 fn_800ACF04(s32, s32);
void fn_80177900(s32, s32);
void fn_80160D0C(f32);

s32 fn_800ACBC0(void) {
    u32 var_r3;

    if ((void *) lbl_80386070 == NULL) {
        return 0;
    }
    if ((((M2C_UNK (*)(M2C_UNK, void *)) M2C_FIELD(lbl_80386070, M2C_UNK (**)(M2C_UNK, void *), 0x204)) != NULL) && ((u8) M2C_FIELD(lbl_80386070, u8 *, 0xE7) != 0)) {
        fn_8015CD34();
        M2C_FIELD(lbl_80386070, M2C_UNK (**)(M2C_UNK, void *), 0x204)(0, lbl_80386070);
        fn_8015CD98();
    }
    M2C_FIELD(lbl_80386070, s8 *, 0xE6) = 2;
    M2C_FIELD(lbl_80386070, s32 *, 0x1B8) = 0;
    M2C_FIELD(lbl_80386070, s8 *, 0xEA) = 0;
    fn_80177900(1, M2C_FIELD(lbl_80386070, s32 *, 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    var_r3 = 0;
    do {
        var_r3 = fn_800ACF04(var_r3, -1);
    } while ((s32) var_r3 >= 0);
    fn_80177900(1, 2);
    M2C_FIELD(lbl_80386070, s8 *, 0xE6) = 0;
    M2C_FIELD(lbl_80386070, s32 *, 0x1A4) = 0;
    M2C_FIELD(lbl_80386070, s32 *, 0x1A8) = 0;
    M2C_FIELD(lbl_80386070, s32 *, 0x1AC) = 0;
    M2C_FIELD(lbl_80386070, s8 *, 0xE8) = 1;
    fn_80177900(2, 1);
    fn_80160D0C(lbl_80388F80);
    fn_80177900(1, M2C_FIELD(lbl_80386070, s32 *, 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    var_r3 = 0;
    do {
        var_r3 = fn_800ACF04(var_r3, -1);
    } while ((s32) var_r3 >= 0);
    fn_80177900(1, 2);
    fn_80177900(2, 0);
    M2C_FIELD(lbl_80386070, s8 *, 0xE8) = 0;
    fn_80177900(1, M2C_FIELD(lbl_80386070, s32 *, 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    var_r3 = 0;
    do {
        var_r3 = fn_800ACF04(var_r3, -1);
    } while ((s32) var_r3 >= 0);
    fn_80177900(1, 2);
    return M2C_FIELD(lbl_80386070, s32 *, 0x218);
}
