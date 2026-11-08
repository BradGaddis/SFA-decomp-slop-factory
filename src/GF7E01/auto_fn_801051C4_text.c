#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025E970;
__declspec(section ".data") extern M2C_UNK lbl_8025E9DC;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385710;
extern s32 lbl_80385AF4;
extern const f32 lbl_80389F50;
extern const f32 lbl_80389F54;

extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB840(s32 *);
extern void fn_8015D25C(void *);
extern void fn_800159AC(void *, void *);
extern void fn_80067D2C(u32, void *, u32, void *, u32);
extern s16 fn_800911D4(s32, void *, s32, s32, f32, f32);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

s16 fn_801051C4(u32 arg0, u32 arg1) {
    Vec3 sp;
    s16 temp_r3;

    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x38);
    M2C_FIELD(arg0, u8 *, 0x151) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), u8 *, 0x16);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0x160) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x164) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x168) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x170) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x30) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x174) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x32) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x34) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
    M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x188) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x180);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x184);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x188);
    M2C_FIELD(arg0, u32 *, 0x140) = (u32) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), s16 *, 0x30) * lbl_80385AF4) / 60);
    M2C_FIELD(arg0, u32 *, 0x144) = (u32) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), s16 *, 0x32) * lbl_80385AF4) / 60);
    M2C_FIELD(arg0, u32 *, 0x148) = (u32) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0xE4), s16 *, 0x34) * lbl_80385AF4) / 60);
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x54);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 4) {
        M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x6C) * 4));
        M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x70) * 4));
        M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x74) * 4));
        M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) *(s32 *)((u8 *)&lbl_8025E9DC + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x78) * 4));
        M2C_FIELD(arg0, s32 *, 0x1B4) = (s32) *(s32 *)((u8 *)&lbl_80385710 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x7C) * 4));
    } else {
        M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x58) * 4));
        M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x5C) * 4));
        M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) *(s32 *)((u8 *)&lbl_8025E970 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x60) * 4));
        M2C_FIELD(arg0, s32 *, 0x1B0) = (s32) *(s32 *)((u8 *)&lbl_8025E9DC + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x64) * 4));
        M2C_FIELD(arg0, s32 *, 0x1B4) = (s32) *(s32 *)((u8 *)&lbl_80385710 + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0x68) * 4));
    }
    fn_8015D1C4();
    fn_8015D840(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88));
    sp = *(Vec3 *)(void *)(arg0 + 0x90);
    fn_800FB840((s32 *)&sp);
    fn_8015D25C((void *)(arg0 + 0x40));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1B0) != 0) {
        fn_800159AC((void *)(arg0 + 0xF0), (void *)(arg0 + 0x40));
        fn_80067D2C((u32) M2C_FIELD(arg0, s32 *, 0x1B0), (void *)arg0, 0U, (void *)(arg0 + 0xF0), 0x17FFU);
    }
    temp_r3 = fn_800911D4(0x7DU, (void *)(arg0 + 0x80), 0U, 0U, lbl_80389F54, lbl_80389F50);
    M2C_FIELD(arg0, s16 *, 0x200) = temp_r3;
    return temp_r3;
}
