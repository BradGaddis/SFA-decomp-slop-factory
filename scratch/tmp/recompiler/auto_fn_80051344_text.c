#include "types.h"

extern "C" {

typedef struct { f32 unk0; f32 unk4; } Tmp51344;

extern u32 fn_8008C238();
extern u32 fn_800493AC(u32, f32, f32);
extern u32 fn_8004980C(u32);
extern u32 fn_8008C260(u32, u32, u32, u32);
extern u32 fn_8015EB54(Tmp51344 *, u32);
extern u32 fn_8015D1C4();
extern u32 fn_80046740(u32);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385AE8;
extern u32 lbl_80385B14;
extern const f32 lbl_80387918;
extern const f32 lbl_80387930;
extern f32 lbl_80387934;

u32 fn_80051344(u32 arg0) {
    Tmp51344 sp8;
    s32 temp_r5;
    u32 var_r3;

    if ((u32) lbl_80385B14 == (u8) M2C_FIELD(arg0, u8 *, 0xE6)) {
        fn_80046740(arg0);
        M2C_FIELD(((u8 *) &lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x380) / lbl_80387930);
    }
    fn_8015D1C4();
    fn_8015EB54(&sp8, arg0 + 0x338);
    M2C_FIELD(arg0, f32 *, 0x344) = sp8.unk4;
    fn_8015D1C4();
    var_r3 = fn_8015EB54(&sp8, arg0 + 0x348);
    M2C_FIELD(arg0, f32 *, 0x354) = sp8.unk4;
    if (M2C_FIELD(arg0, u8 *, 0x156) != 0) {
        if ((M2C_FIELD(arg0, f32 *, 0x270) <= lbl_80387918) || (lbl_80385AE8 & 1) || (M2C_FIELD(arg0, s16 *, 0x268) <= 0)) {
            temp_r5 = M2C_FIELD(arg0, s32 *, 0x300);
            fn_8008C260(temp_r5 + 0x50, temp_r5 + 0x80, temp_r5 + 0x40, 2);
            M2C_FIELD(arg0, s8 *, 0x15B) = 0;
            fn_8004980C(arg0);
            fn_800493AC(arg0, lbl_80387934, lbl_80387918);
            fn_8008C238();
        }
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 1);
        var_r3 = 1;
    }
    return var_r3;
}

}
