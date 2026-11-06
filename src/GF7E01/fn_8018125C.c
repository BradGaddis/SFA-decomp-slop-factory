#include "types.h"

typedef struct S_fn_8018125C_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 pad_008[0x30];
    s32 f_038;
} S_fn_8018125C_0;
extern void fn_80181324(s32);
extern void memset(s32, s32, s32);
extern s32 lbl_80386AE0;
extern u32 lbl_80295CA8[];
typedef struct { u8 pad[0xA]; u8 fA; u8 pad2; } Ent;
extern Ent lbl_802FCB08[];

void fn_8018125C(void *arg0) {
    s32 temp_r5;
    u8 temp_r0;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r0 = lbl_802FCB08[temp_r5].fA;
    switch ((s8) temp_r0) {
    case -1:
        lbl_80386AE0 |= lbl_80295CA8[temp_r5];
        memset((s32) arg0, 0, 0x38);
        M2C_FIELD(arg0, s32 *, 4) = -1;
        return;
    case -2:
        memset((s32) arg0, 0, 0x38);
        M2C_FIELD(arg0, s32 *, 4) = -2;
        return;
    case -3:
        M2C_FIELD(arg0, s32 *, 4) = -3;
        return;
    case 0:
        fn_80181324((s32) arg0);
        return;
    }
}
