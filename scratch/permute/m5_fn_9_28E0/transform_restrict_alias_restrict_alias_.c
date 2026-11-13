#include "types.h"

extern u8 lbl_9_bss_0[];
extern u8 lbl_9_data_10[];
extern u8 lbl_9_data_70[];
extern const f32 lbl_9_rodata_CC;
extern const f32 lbl_9_rodata_D0;
extern const f32 lbl_9_rodata_E0;
extern const f32 lbl_9_rodata_E4;
extern const f32 lbl_9_rodata_E8;
extern const f32 lbl_9_rodata_EC;
extern const f32 lbl_9_rodata_F0;
extern const f32 lbl_9_rodata_104;
extern const f32 lbl_9_rodata_120;
extern const f32 lbl_9_rodata_138;
extern const f32 lbl_9_rodata_174;
extern const f32 lbl_9_rodata_178;
extern const f32 lbl_9_rodata_17C;
extern const f32 lbl_9_rodata_180;
extern const f32 lbl_9_rodata_184;

void fn_80016FA8(void);
void fn_8017A6A8(void);
void fn_80196640(u32 a, s32 b, s32 c, s32 d, s32 e);
void fn_80177C48(void *p);
void fn_80177DE8(s32 a, s32 b);
void fn_80177E2C(s32 a, s32 b);
void fn_80177EC8(s32 a, f32 r, f32 g, f32 b);
void fn_80177EF0(s32 a, f32 r, f32 g, f32 b);
void fn_80177E7C(s32 a, f32 r, f32 g, f32 b);
void fn_80177F18(s32 a, s32 b);
void fn_80177F38(f32 a, f32 b, f32 c);
void fn_8016255C(s32 a, f32 b, f32 c);
void fn_801625C0(s32 a, f32 b, f32 c);
void fn_80162610(s32 a);
void fn_80176098(f32 a, f32 b, f32 c, f32 d);
void fn_80180218(u32 a, f32 b, f32 c, f32 d);
u32 fn_800AC854(s32 a);
void fn_800AC9BC(s32 a);
void fn_800B0E68(s32 a);
u32 fn_800C3A04(u8 *obj);
void fn_800C3E38(u32 a);

void fn_9_28E0(u8 * __restrict obj) {
    u8 *self = obj;
    u8 *bss = lbl_9_bss_0;
    s32 i;

    fn_80016FA8();
    fn_8017A6A8();
    fn_80196640(0x10020000, 0x260, 0xF0, 3, 0);

    *(f32 *) (lbl_9_data_70 + 0) = lbl_9_rodata_120;
    *(f32 *) (bss + 0x280) = lbl_9_rodata_CC;
    *(f32 *) (bss + 0x284) = lbl_9_rodata_174;
    *(f32 *) (bss + 0x288) = lbl_9_rodata_178;
    *(f32 *) (bss + 0x290) = lbl_9_rodata_CC;
    *(f32 *) (bss + 0x294) = lbl_9_rodata_CC;
    *(f32 *) (bss + 0x298) = lbl_9_rodata_D0;
    *(f32 *) (bss + 0x2A0) = lbl_9_rodata_CC;
    *(f32 *) (bss + 0x2A4) = lbl_9_rodata_D0;
    *(f32 *) (bss + 0x2A8) = lbl_9_rodata_CC;
    *(u32 *) (bss + 0x2B0) = 0;
    *(u32 *) (bss + 0x2B4) = 0;
    *(u32 *) (bss + 0x2B8) = 0;

    *(f32 *) (lbl_9_data_10 + 0x00) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x04) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x08) = lbl_9_rodata_E0;
    *(f32 *) (lbl_9_data_10 + 0x0C) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x10) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x14) = lbl_9_rodata_D0;
    *(f32 *) (lbl_9_data_10 + 0x18) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x1C) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x20) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x24) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_10 + 0x28) = lbl_9_rodata_E0;
    *(f32 *) (lbl_9_data_10 + 0x2C) = lbl_9_rodata_CC;

    *(f32 *) (lbl_9_data_70 + 0x04) = lbl_9_rodata_120;
    *(f32 *) (lbl_9_data_70 + 0x08) = lbl_9_rodata_D0;
    *(f32 *) (lbl_9_data_70 + 0x0C) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_70 + 0x10) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x14) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x18) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x1C) = lbl_9_rodata_CC;
    *(f32 *) (lbl_9_data_70 + 0x20) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x24) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x28) = lbl_9_rodata_E4;
    *(f32 *) (lbl_9_data_70 + 0x2C) = lbl_9_rodata_CC;

    fn_80177C48(bss + 0x2B0);

    for (i = 0; i < 8; i++) {
        fn_80177DE8(i, 0);
    }
    for (i = 0; i < 2; i++) {
        fn_80177E2C(i, 1);
        fn_80177EC8(i, *(f32 *) (lbl_9_data_70 + i * 0x10 + 0),
                   *(f32 *) (lbl_9_data_70 + i * 0x10 + 4),
                   *(f32 *) (lbl_9_data_70 + i * 0x10 + 8));
        fn_80177EF0(i, *(f32 *) (lbl_9_data_70 + i * 0x10 + 0),
                   *(f32 *) (lbl_9_data_70 + i * 0x10 + 4),
                   *(f32 *) (lbl_9_data_70 + i * 0x10 + 8));
        fn_80177E7C(i, *(f32 *) (lbl_9_data_10 + i * 0x10 + 0),
                   *(f32 *) (lbl_9_data_10 + i * 0x10 + 4),
                   *(f32 *) (lbl_9_data_10 + i * 0x10 + 8));
        fn_80177F18(i, 0x40);
        fn_80177DE8(i, 1);
    }

    fn_80177F38(lbl_9_rodata_17C, lbl_9_rodata_17C, lbl_9_rodata_E4);
    fn_80177E2C(0, 1);
    fn_80177E2C(1, 2);
    fn_8016255C(0, lbl_9_rodata_180, lbl_9_rodata_138);
    fn_801625C0(0, lbl_9_rodata_184, lbl_9_rodata_EC);
    fn_80162610(0);

    if (*(s32 *) (bss + 0x2E4) != 0) {
        fn_80176098(lbl_9_rodata_D0, lbl_9_rodata_D0, lbl_9_rodata_D0,
                    lbl_9_rodata_CC);
        for (i = 0; i < 8; i++) {
            fn_80177DE8(i, i != 0);
            fn_80177EC8(i, lbl_9_rodata_CC, lbl_9_rodata_CC,
                       lbl_9_rodata_CC);
            fn_80177EF0(i, lbl_9_rodata_CC, lbl_9_rodata_CC,
                       lbl_9_rodata_CC);
        }
    } else {
        fn_80176098(lbl_9_rodata_CC, lbl_9_rodata_CC, lbl_9_rodata_CC,
                    lbl_9_rodata_CC);
    }

    fn_80180218(0x18E3, lbl_9_rodata_E8, lbl_9_rodata_104,
                lbl_9_rodata_F0);

    *(f32 *) (self + 0x110) = lbl_9_rodata_CC;
    *(u32 *) (self + 0x108) = 1;
    *(u32 *) (self + 0x124) = 0;
    *(u32 *) (self + 0x120) = 0;
    *(u32 *) (self + 0x118) = 0xFFFFFFFF;
    *(u32 *) (self + 0x11C) = 0;
    *(u32 *) (self + 0x138) = 0;
    *(u32 *) (self + 0x3C) = fn_800AC854(0);
    fn_800AC9BC(0);
    fn_800B0E68(1);
    *(u32 *) (self + 0x40) = fn_800C3A04(self);
    fn_800C3E38(*(u32 *) (self + 0x40));
}
