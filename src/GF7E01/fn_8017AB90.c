#include "types.h"

extern u32 fn_8017C434(u32, s32);
extern void fn_8017E1E0(u32, s32);
extern void fn_80158E10(u32, u32, u32, u32);
extern void fn_80158838(u32, u32, u32, u32);
extern void fn_801588E8(u32, u32, u32, u32);
extern void fn_80159194(u32, u32);
extern u8 *lbl_803869E0;
extern u32 lbl_80386AA4;
extern s32 lbl_80386AA8;
extern u32 lbl_80386AAC;
extern u32 lbl_80386AB0;

s32 fn_8017AB90(void) {
    u32 base;
    u32 obj;
    u32 t;

    if (lbl_80386AB0 == 2) {
        lbl_80386AB0 = 1;
    } else if (lbl_80386AB0 == 1) {
        fn_8017E1E0(lbl_80386AA4, -0xF);
        lbl_80386AB0 = 0;
    }

    if (lbl_80386AAC == 2) {
        base = lbl_80386AA4;
        t = fn_8017C434(M2C_FIELD(base, u32 *, 0x10) + 0x90, -0x10);
        if (t == 0) {
            obj = base + 0x14;
        } else {
            obj = t;
        }
        if (M2C_FIELD(M2C_FIELD(obj, void **, 0), u32 (**)(u32), 0x24)(obj) != 0) {
            lbl_80386AAC = 0;
            return 0;
        }
        fn_80158E10(0, 0, 0, 0);
        fn_80158838(0, 0, (u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 6));
        fn_801588E8((u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 6), M2C_FIELD(obj, u32 *, 4), 0);
        fn_80159194(M2C_FIELD(obj, u32 *, 0x1C), 0);
        fn_80158E10((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x19), (u32) (lbl_803869E0 + 0x1A), 1, (u32) (lbl_803869E0 + 0x32));
        lbl_80386AA8 = 1;
        lbl_80386AAC = 1;
    } else if (lbl_80386AAC == 1) {
        base = lbl_80386AA4;
        t = fn_8017C434(M2C_FIELD(base, u32 *, 0x10) + 0x90, -0x10);
        if (t == 0) {
            obj = base + 0x14;
        } else {
            obj = t;
        }
        if (M2C_FIELD(M2C_FIELD(obj, void **, 0), u32 (**)(u32), 0x24)(obj) != 0) {
            lbl_80386AAC = 0;
            return 0;
        }
        fn_8017E1E0(lbl_80386AA4, -0x10);
        lbl_80386AAC = 0;
    }
    return 1;
}
