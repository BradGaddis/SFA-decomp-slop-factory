#include "types.h"

void fn_80070C78(void *, f32, f32);
f32 fn_80070B80(void);
void fn_80162610(s32);
u32 fn_8016255C(s32, f32, f32);
void fn_801625C0(u32, f32, f32, f32);
void fn_8015D214(void *);
void fn_80162108(s32);
void fn_801621B0(s32, f32);
void fn_8008ABB4(void);
f32 fn_8015ECE4(void *);

extern u8 *lbl_80385B10;
extern f32 lbl_80386EF8;
extern const f32 lbl_80386EFC;
extern f32 lbl_80386F00;
extern f32 lbl_80386F04;

void fn_8001FA30(u32 arg0) {
    f32 sp8[3];
    f32 f31;
    f32 f30;
    f32 e8;
    u32 ret;

    if ((M2C_FIELD(arg0, u8 *, 5) & 0x20) && (M2C_FIELD(arg0, s32 *, 0xA8) > 0)) {
        fn_80070C78((void *) (arg0 + 0x80), M2C_FIELD(arg0, f32 *, 0xEC),
                    M2C_FIELD(arg0, f32 *, 0xF0));
        f30 = fn_80070B80();
        if (!(f30 <= lbl_80386EFC)) {
            e8 = M2C_FIELD(arg0, f32 *, 0xE8);
            if (e8 > lbl_80386EFC) {
                f31 = (lbl_80386F00 * e8) + lbl_80386F00;
                sp8[0] = M2C_FIELD(arg0, f32 *, 0x70) - M2C_FIELD(lbl_80385B10, f32 *, 0x40);
                sp8[1] = M2C_FIELD(arg0, f32 *, 0x74) - M2C_FIELD(lbl_80385B10, f32 *, 0x44);
                sp8[2] = M2C_FIELD(arg0, f32 *, 0x78) - M2C_FIELD(lbl_80385B10, f32 *, 0x48);
                fn_80162610(1);
                ret = fn_8016255C(0, lbl_80386EFC, lbl_80386F04 * fn_8015ECE4(sp8));
                fn_801625C0(ret, f31, f31, f31);
            }
            fn_8015D214((void *) (arg0 + 0x40));
            if (f30 >= lbl_80386EF8) {
                fn_80162108(M2C_FIELD(arg0, s32 *, 0xA8));
            } else {
                fn_801621B0(M2C_FIELD(arg0, s32 *, 0xA8), f30);
            }
            if (M2C_FIELD(arg0, f32 *, 0xE8) > lbl_80386EFC) {
                fn_8008ABB4();
                fn_80162610(0);
            }
        }
    }
}
