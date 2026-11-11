#include "types.h"

__declspec(section ".data") extern volatile f32 lbl_17_rodata_130;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_D8;
__declspec(section ".data") extern f32 lbl_17_rodata_200;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
/* retail addresses these with HA/LO; a plain extern emits SDA21, which dtk cannot
   write into a REL (Unsupported relocation kind PpcEmbSda21) */
extern s32 lbl_80385AFC[];
extern f32 lbl_80385B08[];

extern f32 fn_8003C890(f32 arg);
extern f32 fn_8015F068(s32 arg);

void fn_17_A194(void *arg0) {
    s32 temp_r30;
    u8 *p;
    u8 *q;

    switch (M2C_FIELD(arg0, s32 *, 0x34)) {
    case 0:
        p = M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x10), u8 **, 0x10);
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x10C);
        M2C_FIELD(arg0, s32 *, 0x110) =
            (temp_r30 - (s32)fn_8003C890(lbl_17_rodata_200 * M2C_FIELD(p, f32 *, 0x114)) + 0xB) % 6;
        if (M2C_FIELD(arg0, u8 **, 0x100)[M2C_FIELD(arg0, s32 *, 0x110) + 0x17E] == 1) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32)(M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x114) =
            (s32)(M2C_FIELD(arg0, s32 *, 0x114) + ((lbl_80385AFC[0] << 0xA) >> 8));
        if ((s32)M2C_FIELD(arg0, s32 *, 0x114) >= 0x4000) {
            M2C_FIELD(arg0, f32 *, 0x118) = lbl_17_rodata_D8;
            M2C_FIELD(arg0, s32 *, 0x34) = (s32)(M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        break;
    case 2: {
        f32 lim = lbl_17_rodata_C0;
        M2C_FIELD(arg0, f32 *, 0x118) = (f32)(M2C_FIELD(arg0, f32 *, 0x118) - lbl_80385B08[0]);
        if (M2C_FIELD(arg0, f32 *, 0x118) <= lim) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32)(M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        break;
    }
    case 3:
        M2C_FIELD(arg0, s32 *, 0x114) =
            (s32)(M2C_FIELD(arg0, s32 *, 0x114) + ((lbl_80385AFC[0] * 0x600) >> 8));
        if ((s32)M2C_FIELD(arg0, s32 *, 0x114) >= 0xC000) {
            M2C_FIELD(arg0, s32 *, 0x114) = -0x4000;
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        }
        break;
    }
    {
        f32 r = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x114));
        f32 a = lbl_17_rodata_130;
        M2C_FIELD(arg0, s32 *, 0x90) =
            -(s32)((lbl_17_rodata_E0 * ((a * r) + a)) / lbl_17_rodata_E8);
    }
}
