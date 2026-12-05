#include "types.h"

typedef struct { s32 a; s32 b; } Pair;

extern void fn_800D335C(void *, void *, s32, s32, s32, s32, s32, s32, f32);
extern void fn_800D235C(void *, f32);
extern void fn_800D2044(void *, s32);
extern void fn_800D1FE0(void *, s32);
extern s32 fn_800D14F0(void *, s32);
extern void fn_800C9B60(void *);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern void fn_800D13CC(void *, void *, s32, s32, void *, s32, f32);
extern void fn_80067B58(s32);
__declspec(section ".data") extern s32 lbl_12_rodata_1F0;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_2A4;
__declspec(section ".data") extern f32 lbl_12_rodata_2F8;
__declspec(section ".data") extern f32 lbl_12_rodata_2FC;
__declspec(section ".data") extern const f32 lbl_12_rodata_300;
extern f32 lbl_80385B08;
extern Pair lbl_80386170;

void fn_12_5648(void *arg0, s32 arg1) {
    u8 *self = arg0;
    u32 sp34[3];
    Pair p30;
    Pair p28;
    Pair p20;
    Pair p18;
    Pair p10;
    s32 sp8;
    void *pt;
    f32 *k2F8 = &lbl_12_rodata_2F8;
    f32 temp_f1;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r30;
    u8 *var_r29;
    u8 *var_r5;
    void *temp_r6;
    u16 temp_r4;
    pt = M2C_FIELD(self, void **, 0x368);
    if ((s32) M2C_FIELD(pt, u8 *, 0x1F0) == 1) {
        temp_f1 = M2C_FIELD(self, f32 *, 0x374);
        if (temp_f1 <= lbl_12_rodata_234) {
            if ((u16) M2C_FIELD(self, u16 *, 8) == 0) {
                if ((s8) M2C_FIELD(self, u8 *, 0x378) != (s8) M2C_FIELD(self, u8 *, 0x379)) {
                    var_r29 = self;
                    fn_800D335C(&sp34, &lbl_80386170, 0, 0x225, 0, 0, 0, 1, *k2F8);
                    p30 = lbl_80386170;
                    fn_800D235C(&p30, lbl_12_rodata_2FC);
                    p28 = lbl_80386170;
                    fn_800D2044(&p28, 1);
                    p20 = lbl_80386170;
                    fn_800D1FE0(&p20, 0x50);
                    p18 = lbl_80386170;
                    if (fn_800D14F0(&p18, 0x100) != 0) {
                        var_r30 = 0;
                        for (; var_r30 < (s8) M2C_FIELD(self, u8 *, 0x378); var_r30++, var_r29 += 0xC0) {
                            if (var_r30 == (s8) M2C_FIELD(self, u8 *, 0x379)) {
                                fn_8009145C(0x46, (void *) (var_r29 + 0x70), 0, 0, lbl_12_rodata_240, lbl_12_rodata_234);
                                sp8 = lbl_12_rodata_1F0;
                                p10 = lbl_80386170;
                                fn_800D13CC(&p10, var_r29 + 0x70, 0, 0, &sp8, 0, lbl_12_rodata_240);
                                M2C_FIELD(self, u8 *, 0x379) = (u8) (M2C_FIELD(self, u8 *, 0x379) + 1);
                                temp_r3 = M2C_FIELD(var_r29, s32 *, 0x34);
                                if (temp_r3 >= 0) {
                                    fn_80067B58(temp_r3);
                                }
                                M2C_FIELD(self, f32 *, 0x374) = (f32) lbl_12_rodata_2A4;
                            }
                        }
                    } else {
                        fn_800C9B60(&lbl_80386170);
                    }
                }
            } else {
                var_r5 = self;
                var_ctr = arg1;
                for (; var_ctr > 0; var_ctr--) {
                    temp_r6 = M2C_FIELD(var_r5, void **, 0x328);
                    if ((u32) M2C_FIELD(temp_r6, u32 *, 0) == (u32) M2C_FIELD(var_r5, u32 *, 0x32C)) {
                        temp_r4 = M2C_FIELD(temp_r6, u16 *, 0x100);
                        if (!(temp_r4 & 0x4000)) {
                            M2C_FIELD(temp_r6, u16 *, 0x100) = (u16) (temp_r4 | 0x6000);
                            M2C_FIELD(self, f32 *, 0x374) = (f32) lbl_12_rodata_300;
                            return;
                        }
                    }
                    var_r5 += 8;
                }
            }
        } else {
            M2C_FIELD(self, f32 *, 0x374) = (f32) (temp_f1 - lbl_80385B08);
        }
    }
}
