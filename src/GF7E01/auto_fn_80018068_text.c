#include "types.h"

extern f32 fn_8015EFD0(s16 arg0);
extern f32 fn_800119A0(f32 *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern const f32 lbl_80386D50;
extern const f32 lbl_80386D54;
extern f32 lbl_80386D58;
extern const f32 lbl_80386D5C;
extern const f32 lbl_80386D60;
extern const f32 lbl_80386D64;
extern const f32 lbl_80386D68;

u32 fn_80018068(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp[3];
    f32 f2;
    f32 f31;
    f32 f3;
    f32 f5;
    f32 f6;
    f32 f30;
    f32 d;
    s32 end;
    s32 i;
    u32 result;
    void *cur;

    f3 = farg2;
    f2 = lbl_80386D50;
    cur = M2C_FIELD(&lbl_802B2900, void **, 0);
    f31 = (f2 * -M2C_FIELD(lbl_80385190, f32 *, 0x8C)) / lbl_80386D54;
    if ((s32) lbl_80385194 >= 3) {
        f31 *= lbl_80386D58;
    }
    result = arg0;
    i = 0;
    end = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
loop_25:
    if (i < end) {
        if (((u8) M2C_FIELD(cur, u8 *, 4) == 5) && (cur != NULL) && ((s8) M2C_FIELD(cur, u8 *, 0x1FA) != (s32) arg0) && ((s8) M2C_FIELD(cur, u8 *, 0x1FE) != 0)) {
            sp[0] = M2C_FIELD(cur, f32 *, 0x13C);
            sp[1] = M2C_FIELD(cur, f32 *, 0x140) + lbl_80386D5C;
            sp[2] = M2C_FIELD(cur, f32 *, 0x144);
            f30 = fn_800119A0(sp, lbl_80385190, lbl_80385190 + 0xC, (s32) M2C_FIELD(lbl_80385190, s16 *, 0x12), (s32) M2C_FIELD(lbl_80385190, s16 *, 0x14), sp[2], f2, f3);
            f5 = lbl_80386D5C / fn_8015EFD0((s16) M2C_FIELD(lbl_80385190, s16 *, 0x14) >> 1);
            f3 = sp[2];
            f2 = lbl_80386D60;
            f6 = f2 * M2C_FIELD(lbl_80385190, f32 *, 0x20);
            if (f3 > f31) {
                if (lbl_80386D64 == f3) {
                    f31 = lbl_80386D64;
                    result = (u32) (s8) M2C_FIELD(cur, u8 *, 0x1FA);
                } else if (f3 < lbl_80386D64) {
                    d = f5 * f30;
                    if (sp[0] + d >= lbl_80386D68) {
                        if (sp[0] - d <= f2) {
                            f2 = sp[1];
                            if (f2 + d >= -f6) {
                                if (f2 - d <= f6) {
                                    f31 = f3;
                                    result = (u32) (s8) M2C_FIELD(cur, u8 *, 0x1FA);
                                }
                            }
                        }
                    }
                } else if (f3 > lbl_80386D64) {
                    if (f3 <= lbl_80386D5C) {
                        f2 = sp[0];
                        d = f5 * -f30;
                        if (f2 + d >= lbl_80386D68) {
                            if (f2 - d <= lbl_80386D60) {
                                f2 = sp[1];
                                if (f2 + d >= -f6) {
                                    if (f2 - d <= f6) {
                                        f31 = f3;
                                        result = (u32) (s8) M2C_FIELD(cur, u8 *, 0x1FA);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        cur = M2C_FIELD(cur, void **, 0x18);
        i += 1;
        goto loop_25;
    }
    M2C_FIELD(lbl_80385190, s16 *, 0xB8) = (s16) arg0;
    M2C_FIELD(lbl_80385190, s16 *, 0xBA) = (s16) result;
    return (u32) lbl_80385190;
}