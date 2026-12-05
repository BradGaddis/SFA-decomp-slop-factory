#include "types.h"

/* Callees: signatures derived from the retail argument setup
 * (GPR count from the li/mr/addi runs, FPR count from the lfs/lfd runs). */
extern void fn_8011591C(void *a, void *b);
extern void fn_8015E904(void *a, void *b);
extern s32 fn_8015F430(void);
extern void fn_8015EDF0(void *out, void *in, void *mtx, f32 ang);
extern f32 fn_8015EFD0(s32 ang);
extern f32 fn_8015F068(s32 ang);
extern void *fn_8003D1D4(void *list, void *self, s32 a, s32 b);
extern void fn_80118864(void *obj, void *pos, void *v, s32 a, s32 b, f32 s);
extern void fn_8009145C(s32 a, void *pos, s32 b, s32 c, f32 s, f32 t);
extern void fn_800CDEF4(s32 a, s32 b, s32 c, void *pos, s32 d, s32 e, f32 s);
extern s32 fn_80025264(void *desc, f32 ang);
extern void fn_80065284(void *out, void *desc, void *self, s32 n, f32 ang);
extern void fn_80025960(void *a, void *b);
extern s32 fn_8003CFD0(void *list, void *self);
extern f32 fn_8015ECE4(void *v);
extern f32 fn_80063274(void *a, void *v, void *b, void *self, s32 n, f32 s, f32 t);
extern void fn_801186A8(void *self, void *pos, s32 a, s32 b);
extern s32 fn_8008C92C(void *a, void *b, void *c, void *d, s32 e, s32 f, s32 g);

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern const f32 lbl_8038A5CC;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A5EC;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A618;
extern const f32 lbl_8038A61C;
extern const f32 lbl_8038A620;

s32 fn_801172B8(u8 *arg0) {
    /* Retail's prologue aligns the frame dynamically (clrlwi/subfic/stwux) and sizes
     * it 0x1e0, i.e. one local is 16-byte aligned.  The frame is therefore declared
     * as the two blocks retail's own slot map splits into: the aligned 0x40 block
     * lands at r1+0x10 (the five 12-byte vectors) and the plain 0x108 block lands at
     * r1+0x50 (the two 0x84-byte spawn descriptors), which puts MWCC's int->float
     * scratch at r1+0x158 exactly as retail has it.  Every slot name below is
     * retail's own r1 offset. */
    u8 sp_frame_a[0x40] __attribute__((aligned(16)));
    u8 sp_frame_b[0x108];
#define arg_sp10 (*(f32 *)(sp_frame_a + 0x0))
#define arg_sp14 (*(f32 *)(sp_frame_a + 0x4))
#define arg_sp18 (*(f32 *)(sp_frame_a + 0x8))
#define arg_sp1C (*(f32 *)(sp_frame_a + 0xC))
#define arg_sp20 (*(f32 *)(sp_frame_a + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame_a + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame_a + 0x18))
#define arg_sp2C (*(f32 *)(sp_frame_a + 0x1C))
#define arg_sp30 (*(f32 *)(sp_frame_a + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame_a + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame_a + 0x28))
#define arg_sp3C (*(f32 *)(sp_frame_a + 0x2C))
#define arg_sp40 (*(f32 *)(sp_frame_a + 0x30))
#define arg_sp44 (*(f32 *)(sp_frame_a + 0x34))
#define arg_sp48 (*(f32 *)(sp_frame_a + 0x38))
#define arg_sp50 (*(u32 *)(sp_frame_b + 0x0))
#define arg_sp54 (*(f32 *)(sp_frame_b + 0x4))
#define arg_sp58 (*(f32 *)(sp_frame_b + 0x8))
#define arg_sp5C (*(f32 *)(sp_frame_b + 0xC))
#define arg_sp60 (*(f32 *)(sp_frame_b + 0x10))
#define arg_sp70 (*(u8 *)(sp_frame_b + 0x20))
#define arg_sp74 (*(s32 *)(sp_frame_b + 0x24))
#define arg_sp78 (*(s16 *)(sp_frame_b + 0x28))
#define arg_sp7A (*(s8 *)(sp_frame_b + 0x2A))
#define arg_sp7C (*(s16 *)(sp_frame_b + 0x2C))
#define arg_sp82 (*(s16 *)(sp_frame_b + 0x32))
#define arg_sp84 (*(f32 *)(sp_frame_b + 0x34))
#define arg_sp88 (*(f32 *)(sp_frame_b + 0x38))
#define arg_sp8C (*(f32 *)(sp_frame_b + 0x3C))
#define arg_sp90 (*(f32 *)(sp_frame_b + 0x40))
#define arg_sp94 (*(f32 *)(sp_frame_b + 0x44))
#define arg_sp98 (*(f32 *)(sp_frame_b + 0x48))
#define arg_spA8 (*(f32 *)(sp_frame_b + 0x58))
#define arg_spAC (*(u32 *)(sp_frame_b + 0x5C))
#define arg_spB0 (*(u32 *)(sp_frame_b + 0x60))
#define arg_spB4 (*(f32 *)(sp_frame_b + 0x64))
#define arg_spB8 (*(f32 *)(sp_frame_b + 0x68))
#define arg_spBC (*(f32 *)(sp_frame_b + 0x6C))
#define arg_spC0 (*(f32 *)(sp_frame_b + 0x70))
#define arg_spC4 (*(f32 *)(sp_frame_b + 0x74))
#define arg_spC8 (*(f32 *)(sp_frame_b + 0x78))
#define arg_spCC (*(f32 *)(sp_frame_b + 0x7C))
#define arg_spD0 (*(u8 *)(sp_frame_b + 0x80))
#define arg_spD4 (*(u32 *)(sp_frame_b + 0x84))
#define arg_spD8 (*(f32 *)(sp_frame_b + 0x88))
#define arg_spDC (*(f32 *)(sp_frame_b + 0x8C))
#define arg_spE0 (*(f32 *)(sp_frame_b + 0x90))
#define arg_spE4 (*(f32 *)(sp_frame_b + 0x94))
#define arg_spF4 (*(u8 *)(sp_frame_b + 0xA4))
#define arg_spF8 (*(s32 *)(sp_frame_b + 0xA8))
#define arg_spFC (*(s16 *)(sp_frame_b + 0xAC))
#define arg_spFE (*(s8 *)(sp_frame_b + 0xAE))
#define arg_sp100 (*(s16 *)(sp_frame_b + 0xB0))
#define arg_sp106 (*(s16 *)(sp_frame_b + 0xB6))
#define arg_sp108 (*(f32 *)(sp_frame_b + 0xB8))
#define arg_sp10C (*(f32 *)(sp_frame_b + 0xBC))
#define arg_sp110 (*(f32 *)(sp_frame_b + 0xC0))
#define arg_sp114 (*(f32 *)(sp_frame_b + 0xC4))
#define arg_sp118 (*(f32 *)(sp_frame_b + 0xC8))
#define arg_sp11C (*(f32 *)(sp_frame_b + 0xCC))
#define arg_sp12C (*(f32 *)(sp_frame_b + 0xDC))
#define arg_sp130 (*(u32 *)(sp_frame_b + 0xE0))
#define arg_sp134 (*(u32 *)(sp_frame_b + 0xE4))
#define arg_sp138 (*(f32 *)(sp_frame_b + 0xE8))
#define arg_sp13C (*(f32 *)(sp_frame_b + 0xEC))
#define arg_sp140 (*(f32 *)(sp_frame_b + 0xF0))
#define arg_sp144 (*(f32 *)(sp_frame_b + 0xF4))
#define arg_sp148 (*(f32 *)(sp_frame_b + 0xF8))
#define arg_sp14C (*(f32 *)(sp_frame_b + 0xFC))
#define arg_sp150 (*(f32 *)(sp_frame_b + 0x100))
#define arg_sp154 (*(u8 *)(sp_frame_b + 0x104))

    f32 temp_f1;
    f32 var_f27;
    f32 var_f1;
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    u8 *var_r3;
    u8 *out;
    s32 sel;
    s16 v0;

    fn_8011591C(arg0 + 0x100, arg0 + 0x90);
    sel = (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEF);
    v0 = *(s16 *)((u8 *)&lbl_802A3050 + sel * 0x28);
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x100) * (lbl_80385B08 * ((f32)v0 / lbl_8038A5CC));
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x104) * (lbl_80385B08 * ((f32)v0 / lbl_8038A5CC));
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x108) * (lbl_80385B08 * ((f32)v0 / lbl_8038A5CC));
    M2C_FIELD(arg0, f32 *, 0x114) -= lbl_8038A5E8 *
        (lbl_8038A5E8 * (lbl_8038A618 * lbl_80385B08 * lbl_80385B08));
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x110) + arg_sp40;
    arg_sp44 = arg_sp44 + M2C_FIELD(arg0, f32 *, 0x114);
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x118) + arg_sp48;
    M2C_FIELD(arg0, f32 *, 0x80) += arg_sp40;
    M2C_FIELD(arg0, f32 *, 0x84) += arg_sp44;
    M2C_FIELD(arg0, f32 *, 0x88) += arg_sp48;
    fn_8015E904(arg0 + 0x100, &arg_sp40);
    M2C_FIELD(arg0, f32 *, 0xE4) -= lbl_80385B08;
    if (M2C_FIELD(arg0, u16 *, 0x8) >= 0x30) {
        M2C_FIELD(arg0, f32 *, 0xE4) = lbl_8038A5D8;
    }
    if (M2C_FIELD(arg0, f32 *, 0xE4) <= lbl_8038A5D8) {
        var_r27 = -0x3800;
        var_r26 = 0;
        do {
            arg_sp3C = lbl_8038A5D8;
            arg_sp34 = lbl_8038A5D8;
            arg_sp38 = lbl_8038A5EC;
            temp_f1 = (f32)fn_8015F430() / lbl_8038A61C;
            fn_8015EDF0(&arg_sp34, &arg_sp34, arg0 + 0x100, temp_f1);
            var_f27 = fn_8015EFD0(var_r27);
            temp_f1 = fn_8015F068(var_r27);
            arg_sp2C = arg_sp38;
            arg_sp28 = (arg_sp34 * var_f27) - (arg_sp3C * temp_f1);
            arg_sp30 = (arg_sp34 * temp_f1) + (arg_sp3C * var_f27);
            fn_8015E904(&arg_sp28, &arg_sp28);
            var_r27 += 0x700;
            if (var_r27 >= 0x10000) {
                var_r27 -= 0x10000;
            }
            var_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x140);
            if (var_r3 != NULL) {
                M2C_FIELD(var_r3, s32 *, 0x34) = 0;
                M2C_FIELD(var_r3, s32 *, 0x34) |= 0x80;
                M2C_FIELD(var_r3, u8 *, 0xFC) = (u8)(var_r26 & 1);
                fn_80118864(var_r3, arg0 + 0x80, &arg_sp28,
                            (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEE),
                            (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEF), lbl_8038A5D4);
            }
            var_r26++;
        } while (var_r26 < 0x10);
        var_r28 = (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEE);
        var_r26 = (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEF);
        fn_8009145C(0x81, arg0 + 0x80, 0, 0, lbl_8038A5D4, lbl_8038A5D8);
        fn_800CDEF4(0, var_r26, 0, arg0 + 0x80, 0, 1, lbl_8038A5D4);
        arg_spD4 = (u32)arg0;
        arg_spF8 = 0xF70;
        arg_spFC = (s16)var_r26;
        arg_spF4 = 1;
        arg_spFE = (s8)var_r28;
        arg_spD8 = M2C_FIELD(arg0, f32 *, 0x80);
        arg_spDC = M2C_FIELD(arg0, f32 *, 0x84);
        arg_spE0 = M2C_FIELD(arg0, f32 *, 0x88);
        arg_spE4 = (f32)(*(s16 *)((u8 *)&lbl_802A3050 + (u16)var_r26 * 0x28 + 6));
        out = (u8 *)&arg_spD8;
        if (fn_80025264(&arg_spD4, arg_spE4) == 0) {
            arg_sp100 = -1;
            arg_sp130 = 0;
            fn_80065284(out, &arg_sp100, arg0, 0x1FF, arg_spE4);
            if (arg_sp130 != 0) {
                arg_sp134 = arg_sp130;
                arg_sp13C = arg_sp114;
                arg_sp140 = arg_sp118;
                arg_sp144 = arg_sp11C;
                arg_sp148 = arg_sp108;
                arg_sp14C = arg_sp10C;
                arg_sp150 = arg_sp110;
                arg_sp138 = arg_sp12C;
                arg_sp154 = (u8)arg_sp106;
                fn_80025960(&arg_spD4, &arg_sp134);
            }
        }
        return fn_8003CFD0(&lbl_802B2900, arg0);
    }
    M2C_FIELD(arg0, f32 *, 0xE8) += lbl_80385B08;
    if (M2C_FIELD(arg0, f32 *, 0xE8) >= lbl_8038A620) {
        var_r26 = -0x3800;
        var_r27 = 0;
        do {
            arg_sp24 = lbl_8038A5D8;
            arg_sp1C = lbl_8038A5D8;
            arg_sp20 = lbl_8038A5EC;
            temp_f1 = (f32)fn_8015F430() / lbl_8038A61C;
            fn_8015EDF0(&arg_sp1C, &arg_sp1C, arg0 + 0x100, temp_f1);
            var_f27 = fn_8015EFD0(var_r26);
            temp_f1 = fn_8015F068(var_r26);
            arg_sp14 = arg_sp20;
            arg_sp10 = (arg_sp1C * var_f27) - (arg_sp24 * temp_f1);
            arg_sp18 = (arg_sp1C * temp_f1) + (arg_sp24 * var_f27);
            fn_8015E904(&arg_sp10, &arg_sp10);
            var_r26 += 0x700;
            if (var_r26 >= 0x10000) {
                var_r26 -= 0x10000;
            }
            var_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x140);
            if (var_r3 != NULL) {
                M2C_FIELD(var_r3, s32 *, 0x34) = 0;
                M2C_FIELD(var_r3, s32 *, 0x34) |= 0x80;
                M2C_FIELD(var_r3, u8 *, 0xFC) = (u8)(var_r27 & 1);
                fn_80118864(var_r3, arg0 + 0x80, &arg_sp10,
                            (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEE),
                            (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEF), lbl_8038A5D4);
            }
            var_r27++;
        } while (var_r27 < 0x10);
        M2C_FIELD(arg0, f32 *, 0xE8) = lbl_8038A5D8;
    }
    if (M2C_FIELD(arg0, u8 *, 0x17C) & 1) {
        arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x170);
        arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x174);
        arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x178);
        var_f27 = fn_8015ECE4(&arg_sp40);
        fn_8015E904(&arg_sp40, &arg_sp40);
        if (var_f27 < lbl_8038A608) {
            var_f27 = lbl_8038A608;
        }
        var_f1 = fn_80063274(arg0 + 0x170, &arg_sp40, arg0 + 0x180, arg0, 0x10,
                             lbl_8038A5D4, var_f27);
        if (var_f1 > lbl_8038A5D8) {
            arg_sp40 = M2C_FIELD(arg0, f32 *, 0x188) * var_f1;
            arg_sp44 = M2C_FIELD(arg0, f32 *, 0x18C) * var_f1;
            arg_sp48 = M2C_FIELD(arg0, f32 *, 0x190) * var_f1;
            M2C_FIELD(arg0, f32 *, 0x80) += arg_sp40;
            M2C_FIELD(arg0, f32 *, 0x84) += arg_sp44;
            M2C_FIELD(arg0, f32 *, 0x88) += arg_sp48;
            var_r28 = (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEE);
            var_r26 = (s32)(s8)M2C_FIELD(arg0, u8 *, 0xEF);
            fn_8009145C(0x81, arg0 + 0x80, 0, 0, lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0, var_r26, 0, arg0 + 0x80, 0, 1, lbl_8038A5D4);
            arg_sp50 = (u32)arg0;
            arg_sp74 = 0xF70;
            arg_sp78 = (s16)var_r26;
            arg_sp70 = 1;
            arg_sp7A = (s8)var_r28;
            arg_sp54 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp58 = M2C_FIELD(arg0, f32 *, 0x84);
            arg_sp5C = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp60 = (f32)(*(s16 *)((u8 *)&lbl_802A3050 + (u16)var_r26 * 0x28 + 6));
            out = (u8 *)&arg_sp54;
            if (fn_80025264(&arg_sp50, arg_sp60) == 0) {
                arg_sp7C = -1;
                arg_spAC = 0;
                fn_80065284(out, &arg_sp7C, arg0, 0x1FF, arg_sp60);
                if (arg_spAC != 0) {
                    arg_spB0 = arg_spAC;
                    arg_spB8 = arg_sp90;
                    arg_spBC = arg_sp94;
                    arg_spC0 = arg_sp98;
                    arg_spC4 = arg_sp84;
                    arg_spC8 = arg_sp88;
                    arg_spCC = arg_sp8C;
                    arg_spB4 = arg_spA8;
                    arg_spD0 = (u8)arg_sp82;
                    fn_80025960(&arg_sp50, &arg_spB0);
                }
            }
            fn_801186A8(arg0, arg0 + 0x80, 0x10, -2);
            return fn_8003CFD0(&lbl_802B2900, arg0);
        }
        M2C_FIELD(arg0, f32 *, 0x170) = M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x174) = M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x178) = M2C_FIELD(arg0, f32 *, 0x88);
    }
    M2C_FIELD(arg0, u8 *, 0x17C) = M2C_FIELD(arg0, u8 *, 0x17C) + 1;
    return fn_8008C92C(arg0 + 0x80, arg0 + 0x1D0, arg0 + 0x1E8, arg0 + 0x1C0, 0, 6, 0);
}
