#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_130;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_D8;
__declspec(section ".data") extern const f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_17_A194(void const * __restrict arg0) {
    void const *self = arg0;
    s32 temp_r0;
    s32 temp_r30;

    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_r30 = M2C_FIELD(self, s32 *, 0x10C);
        M2C_FIELD(self, s32 *, 0x110) = (s32) (((temp_r30 - (s32) fn_8003C890((s32) M2C_FIELD(M2C_FIELD(self, void **, 0x10), void **, 0x10))) + 0xB) % 6);
        if ((u8) M2C_FIELD((M2C_FIELD(self, s32 *, 0x100) + M2C_FIELD(self, s32 *, 0x110)), u8 *, 0x17E) == 1) {
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 1:
        M2C_FIELD(self, s32 *, 0x114) = (s32) (M2C_FIELD(self, s32 *, 0x114) + ((s32) (lbl_80385AFC << 0xA) >> 8));
        if ((s32) M2C_FIELD(self, s32 *, 0x114) >= 0x4000) {
            M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_17_rodata_D8;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 2:
        M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(self, f32 *, 0x118) == lbl_17_rodata_C0) {
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
        break;
    case 3:
        M2C_FIELD(self, s32 *, 0x114) = (s32) (M2C_FIELD(self, s32 *, 0x114) + ((s32) (lbl_80385AFC * 0x600) >> 8));
        if ((s32) M2C_FIELD(self, s32 *, 0x114) >= 0xC000) {
            M2C_FIELD(self, s32 *, 0x114) = -0x4000;
            M2C_FIELD(self, s32 *, 0x34) = 0;
        }
        break;
    }
    M2C_FIELD(self, s32 *, 0x90) = (s32) -(s32) ((lbl_17_rodata_E0 * ((lbl_17_rodata_130 * fn_8015F068(M2C_FIELD(self, s32 *, 0x114))) + lbl_17_rodata_130)) / lbl_17_rodata_E8);
}
