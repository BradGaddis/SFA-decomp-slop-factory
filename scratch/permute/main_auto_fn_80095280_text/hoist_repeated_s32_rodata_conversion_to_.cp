#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001747C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001A598(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 sp1C;
extern "C" u32 sp40;

__declspec(section ".data") extern M2C_UNK lbl_8022F090;
__declspec(section ".data") extern M2C_UNK lbl_802C41B0;
__declspec(section ".data") extern s32 lbl_802CD178;
extern "C" s32 lbl_80385F44;
extern "C" s32 lbl_80385F48;
extern "C" s32 lbl_80385F50;
extern "C" s32 lbl_80385F54;
extern "C" s32 lbl_80385F74;

extern "C" u32 fn_80095280(u32 arg0) {
    u32 temp_r0;
    s16 *var_r5;
    s32 temp_r4;
    s32 *var_r10;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r8;
    s32 var_ctr_2;
    s32 var_r3;
    s32 var_r8;
    M2C_UNK sp8;
    u32 var_ctr;
    u32 var_r29;
    void *__restrict temp_r9;
    void *__restrict temp_r9_2;
    void *__restrict temp_r9_3;
    void *__restrict temp_r9_4;
    void *__restrict temp_r9_5;
    void *__restrict temp_r9_6;
    u8 *var_r6;

    if ((s32) lbl_80385F74 <= 0) {
        fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return -1U;
    }
    fn_8001747C(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r29 = 0;
    fn_8001A598(arg0, (u32) &sp8, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    if (sp40 == 3) {
        temp_r9 = (void *)(lbl_80385F50 + lbl_80385F54);
        var_r5 = (short *)(*((u8 *)&lbl_8022F090 + (lbl_802CD178 * 4)));
        var_r6 = (unsigned char *) (temp_r9);
loop_5:
        temp_r4 = *var_r5;
        if (temp_r4 >= 0) {
            var_r5 += 2;
            *((u8 *)&lbl_802C41B0 + 0x5490 + (temp_r4 * 4)) = (unsigned char)(var_r6);
            var_r6 += M2C_FIELD(var_r6, s32 *, 8);
            goto loop_5;
        }
        temp_r8 = lbl_80385F48 * 4;
        *((u8 *)&lbl_802C41B0 + 0x6D50 + temp_r8) = lbl_802CD178;
        *((u8 *)&lbl_802C41B0 + 0x6DC8 + temp_r8) = (unsigned char)(temp_r9);
        lbl_80385F54 += sp1C;
        lbl_80385F48 += 1;
    } else {
        var_r29 = -1U;
        lbl_80385F44 |= 0x10;
    }
    if (a = (s32) lbl_80385F74;   /* once, before the first call that uses it */ > 0) {
        temp_r4_2 = lbl_80385F74 - 1;
        var_r8 = 0;
        var_r10 = &lbl_802CD178;
        var_r3 = temp_r4_2;
        if (temp_r4_2 > 0) {
            temp_r0 = (u32) temp_r4_2 >> 2U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    temp_r9_2 = (u8 *)&lbl_802CD178 + ((var_r8 + 1) * 0x10);
                    M2C_FIELD(var_r10, s32 *, 0) = M2C_FIELD(temp_r9_2, s32 *, 0);
                    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
                    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
  temp_r5 = (var_r8 + 3) * 0x10;
                     temp_r9_3 = (u8 *)&lbl_802CD178 + ((var_r8 + 2) * 0x10);
                    temp_r6 = var_r8 + 4;
                    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
                    var_r8 += 4;
                    M2C_FIELD(var_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
                    M2C_FIELD(var_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
                    M2C_FIELD(var_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
                    temp_r9_4 = (u8 *)&temp_r5 + lbl_802CD178;
                    M2C_FIELD(var_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
                    M2C_FIELD(var_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0);
                    M2C_FIELD(var_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_4, s32 *, 4);
                    M2C_FIELD(var_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_4, s32 *, 8);
                    temp_r9_5 = (u8 *)&lbl_802CD178 + (temp_r6 * 0x10);
                    M2C_FIELD(var_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0xC);
                    M2C_FIELD(var_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0);
                    M2C_FIELD(var_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_5, s32 *, 4);
                    M2C_FIELD(var_r10, s32 *, 0x38) = (s32) M2C_FIELD(temp_r9_5, s32 *, 8);
                    M2C_FIELD(var_r10, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0xC);
                    var_r10 += 0x40;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r3 &= 3;
                if (var_r3 != 0) {
                    goto block_13;
                }
            } else {
block_13:
                var_ctr_2 = var_r3;
                do {
                    temp_r6_2 = var_r8 + 1;
                    var_r8 += 1;
                    temp_r9_6 = (u8 *)&lbl_802CD178 + (temp_r6_2 * 0x10);
                    M2C_FIELD(var_r10, s32 *, 0) = M2C_FIELD(temp_r9_6, s32 *, 0);
                    M2C_FIELD(var_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9_6, s32 *, 4);
                    M2C_FIELD(var_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9_6, s32 *, 8);
                    M2C_FIELD(var_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_6, s32 *, 0xC);
                    var_r10 += 0x10;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        lbl_80385F74 = temp_r4_2;
    }
    return var_r29;
}
