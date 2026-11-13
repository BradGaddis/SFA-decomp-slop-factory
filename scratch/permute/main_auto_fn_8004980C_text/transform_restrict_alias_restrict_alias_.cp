#include "types.h"


extern "C" {
__declspec(section ".data") extern M2C_UNK lbl_80227558;
extern u16 lbl_803851F0;

void fn_8004980C(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r4;
    s32 var_r6;
    u16 *var_r8;
    u8 *temp_r11;
    u8 *temp_r4;
    u8 *temp_r6;
    u8 *temp_r8;
    u8 *temp_r9;
    u8 *temp_r9_2;
    u8 *var_r6_2;
    u8 *var_r7;
    u8 *var_r7_2;

    if ((u8) M2C_FIELD(self, u8 *, 0x154) == 2) {
        temp_r4 = (u8 *)&lbl_80227558 + 0x180;
        temp_r9 = temp_r4 + 2;
        var_r7 = self;
        var_r10 = 0;
        var_r6 = 0;
        M2C_FIELD(self, s32 *, 0xA8) = (s32) *(temp_r4 + (M2C_FIELD(self, u8 *, 0x15B) * 0x10));
        var_r8 = &lbl_803851F0;
        M2C_FIELD(M2C_FIELD(self, void **, 0x168), s32 *, 0x68) = (s32) *(temp_r9 + (M2C_FIELD(self, u8 *, 0x15B) * 0x10));
        M2C_FIELD(M2C_FIELD(self, void **, 0x16C), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + 2));
        M2C_FIELD(M2C_FIELD(self, void **, 0x170), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + 4));
        M2C_FIELD(M2C_FIELD(self, void **, 0x174), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + 6));
        M2C_FIELD(M2C_FIELD(self, void **, 0x178), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + 8));
        M2C_FIELD(M2C_FIELD(self, void **, 0x17C), s32 *, 0x68) = (s32) *(temp_r9 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + 0xA));
        M2C_FIELD(M2C_FIELD(self, void **, 0x180), s32 *, 0x68) = (s32) M2C_FIELD((temp_r4 + (M2C_FIELD(self, u8 *, 0x15B) * 0x10)), u16 *, 0xE);
        M2C_FIELD(M2C_FIELD(self, void **, 0x194), s32 *, 0x68) = 0x915;
        var_ctr = 2;
        do {
            if ((u8) *(self + (var_r10 + 0x159)) != 0) {
                temp_r11 = (u8 *)&lbl_80227558 + 0x1B0;
                M2C_FIELD(M2C_FIELD(var_r7, void **, 0x184), s32 *, 0x68) = (s32) *(temp_r11 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + var_r6 + 8));
                M2C_FIELD(M2C_FIELD(var_r7, void **, 0x188), s32 *, 0x68) = (s32) *(temp_r11 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + var_r6 + 0xA));
            } else {
                if ((u8) M2C_FIELD(self, u8 *, 0x101) == 2) {
                    M2C_FIELD(M2C_FIELD(var_r7, void **, 0x184), s32 *, 0x68) = (s32) *var_r8;
                } else {
                    M2C_FIELD(M2C_FIELD(var_r7, void **, 0x184), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x1B0 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + var_r6));
                }
                M2C_FIELD(M2C_FIELD(var_r7, void **, 0x188), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x1B0 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x10) + var_r6 + 2));
            }
            var_r6 += 4;
            var_r7 += 8;
            var_r8 += 2;
            var_r10 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
        return;
    }
    temp_r6 = (u8 *)&lbl_80227558 + 0x1E0;
    var_r10_2 = 0;
    temp_r8 = temp_r6 + 2;
    temp_r9_2 = temp_r6 + 0xE;
    var_r4 = 0;
    var_r6_2 = self;
    var_r7_2 = self;
    M2C_FIELD(self, s32 *, 0xA8) = (s32) *(temp_r6 + (M2C_FIELD(self, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(self, void **, 0x168), s32 *, 0x68) = (s32) *(temp_r8 + (M2C_FIELD(self, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(self, void **, 0x16C), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 2));
    M2C_FIELD(M2C_FIELD(self, void **, 0x170), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 4));
    M2C_FIELD(M2C_FIELD(self, void **, 0x174), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 6));
    M2C_FIELD(M2C_FIELD(self, void **, 0x178), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 8));
    M2C_FIELD(M2C_FIELD(self, void **, 0x17C), s32 *, 0x68) = (s32) *(temp_r8 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 0xA));
    M2C_FIELD(M2C_FIELD(self, void **, 0x188), s32 *, 0x68) = (s32) *(temp_r9_2 + (M2C_FIELD(self, u8 *, 0x15B) * 0x16));
    M2C_FIELD(M2C_FIELD(self, void **, 0x18C), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 2));
    M2C_FIELD(M2C_FIELD(self, void **, 0x190), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 4));
    M2C_FIELD(M2C_FIELD(self, void **, 0x194), s32 *, 0x68) = (s32) *(temp_r9_2 + ((M2C_FIELD(self, u8 *, 0x15B) * 0x16) + 6));
    var_ctr_2 = 2;
    do {
        if ((u8) *(self + (var_r10_2 + 0x159)) != 0) {
            M2C_FIELD(M2C_FIELD(var_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(self, u8 *, 0x15B) * 0xC) + var_r4 + 8));
            M2C_FIELD(M2C_FIELD(var_r7_2, void **, 0x18C), s32 *, 0x68) = -1;
            M2C_FIELD(M2C_FIELD(var_r7_2, void **, 0x188), s32 *, 0x68) = -1;
        } else if ((u8) M2C_FIELD(self, u8 *, 0x154) == 1) {
            M2C_FIELD(M2C_FIELD(var_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(self, u8 *, 0x15B) * 0xC) + var_r4 + 4));
        } else {
            M2C_FIELD(M2C_FIELD(var_r6_2, void **, 0x180), s32 *, 0x68) = (s32) *((u8 *)&lbl_80227558 + 0x224 + ((M2C_FIELD(self, u8 *, 0x15B) * 0xC) + var_r4));
        }
        var_r4 += 2;
        var_r6_2 += 4;
        var_r7_2 += 8;
        var_r10_2 += 1;
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
}
}
