#include "types.h"
extern u32 fn_800C6954();
extern u32 fn_800C6DA0();
extern u32 fn_800C71EC();
extern u32 fn_800C6980();
extern u32 fn_8009FA0C();
extern u32 fn_800C92A4();
extern u32 fn_80109C24();
extern u32 fn_80109C24();
extern u32 fn_80109C24();
extern u32 fn_80109C24();
extern u32 fn_80109C24();
extern u32 fn_80109C24();

__declspec(section ".data") extern M2C_UNK lbl_802991A0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386150;
extern const f32 lbl_80389204;
extern const f32 lbl_80389208;
extern const f32 lbl_8038920C;

u32 fn_800C6808(u32 arg0, u32 arg1) {

    arg0 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0x400U);
    if (arg0 != 0) {
        M2C_FIELD(arg0, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float))((unsigned int)((unsigned int (*)(unsigned int, float))(fn_800C92A4)));
        M2C_FIELD(arg0, void (**)(void *), 0x24) = (void (*)(void *))(fn_8009FA0C);
        switch ((s32) arg1) {                       /* irregular */
        case 0:
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_80389204;
            M2C_FIELD(arg0, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float, float))(fn_800C6980);
            break;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_80389204;
            M2C_FIELD(arg0, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float, float))(fn_800C71EC);
            break;
        case 2:
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) lbl_80389208;
            M2C_FIELD(arg0, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float, float))(fn_800C6DA0);
            break;
        }
        M2C_FIELD(arg0, void (**)(void *), 0x28) = (void (*)(void *))(fn_800C6954);
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
        lbl_80386150 = arg0;
        M2C_FIELD(arg0, s32 *, 0x58) = fn_800A16AC();
        fn_800A16B4(1);
        M2C_FIELD(&lbl_802991A0, f32 *, 8) = (f32) lbl_8038920C;
        M2C_FIELD(&lbl_802991A0, f32 *, 4) = (f32) lbl_8038920C;
        M2C_FIELD(&lbl_802991A0, f32 *, 0) = (f32) lbl_8038920C;
    }
    return arg0;
}
