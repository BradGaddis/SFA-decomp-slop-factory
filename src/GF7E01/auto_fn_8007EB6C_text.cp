#include "types.h"
extern "C" {
void fn_8007E9D8(void *, void *);
void fn_8007EB6C(u32, u32);

M2C_UNK fn_8007E714(u32, u32);                      /* extern */
M2C_UNK fn_8007E8BC(u32, u32);                      /* extern */
typedef struct S12 { u8 pad[0xA]; s16 f; } S12;
__declspec(section ".data") extern S12 lbl_8022C1E0[];

void fn_8007EB6C(u32 arg0, u32 arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    if (lbl_8022C1E0[((s8 *) arg0)[0x1FE]].f & 0x10) {
        fn_8007E9D8((void *) arg0, (void *) arg1);
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x120) = (s16) -M2C_FIELD(arg1, s16 *, 0x56);
    M2C_FIELD(arg0, s16 *, 0x122) = (s16) M2C_FIELD(arg1, s16 *, 0x58);
    M2C_FIELD(arg0, s16 *, 0x124) = (s16) -M2C_FIELD(arg1, s16 *, 0x5A);
    M2C_FIELD(arg0, s16 *, 0x11E) = (s16) M2C_FIELD(arg1, s16 *, 0x5C);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x11E) < -0xC0) {
        M2C_FIELD(arg0, s16 *, 0x11E) = -0xC0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x138) != 0) {
        M2C_FIELD(arg0, s16 *, 0x122) = (s16) -M2C_FIELD(arg0, s16 *, 0x122);
    }
    M2C_FIELD(arg0, s8 *, 0x128) = 0;
    M2C_FIELD(arg0, s8 *, 0x115) = 0;
    M2C_FIELD(arg0, s8 *, 0x111) = 0;
    M2C_FIELD(arg0, s8 *, 0x112) = 0;
    if (M2C_FIELD(arg1, s32 *, 8) & 0x800) {
        M2C_FIELD(arg0, s8 *, 0x111) = 1;
        if (M2C_FIELD(arg1, s32 *, 0x10) & 0x800) {
            M2C_FIELD(arg0, s8 *, 0x112) = 1;
        }
    }
    M2C_FIELD(arg0, s8 *, 0x114) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x10) {
        M2C_FIELD(arg0, s8 *, 0x114) = 1;
    }
    fn_8007E8BC(arg0, arg1);
    M2C_FIELD(arg0, s8 *, 0x116) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x400) {
        M2C_FIELD(arg0, s8 *, 0x116) = 1;
    }
    M2C_FIELD(arg0, s8 *, 0x113) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x200) {
        M2C_FIELD(arg0, s8 *, 0x113) = 1;
    }
    fn_8007E714(arg0, arg1);
    M2C_FIELD(arg0, s8 *, 0x11A) = 0;
    M2C_FIELD(arg0, s8 *, 0x11B) = 0;
    M2C_FIELD(arg0, s8 *, 0x11C) = 0;
    temp_r3 = M2C_FIELD(arg1, s32 *, 8);
    if (!(temp_r3 & 0xC) || !(temp_r3 & 3)) {
        temp_r3_2 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_2 & 2) {
            M2C_FIELD(arg0, s8 *, 0x11B) = 1;
        } else if (temp_r3_2 & 1) {
            M2C_FIELD(arg0, s8 *, 0x11B) = -1;
        }
        temp_r3_3 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_r3_3 & 4) {
            M2C_FIELD(arg0, s8 *, 0x11C) = -1;
        } else if (temp_r3_3 & 8) {
            M2C_FIELD(arg0, s8 *, 0x11C) = 1;
        }
    }
    if (M2C_FIELD(arg1, s32 *, 0x10) & 0x100) {
        M2C_FIELD(arg0, s8 *, 0x11C) = 1;
    }
    M2C_FIELD(arg0, s8 *, 0x117) = 0;
    if (M2C_FIELD(arg1, s32 *, 8) & 0x01000000) {
        M2C_FIELD(arg0, s8 *, 0x117) = 1;
    }
}

}
