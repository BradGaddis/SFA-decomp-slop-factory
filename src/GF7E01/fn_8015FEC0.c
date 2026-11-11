#include "types.h"

extern void *__restrict lbl_803869E0;
extern f32 lbl_8038AC10;
extern const f32 lbl_8038AC14;
extern const f64 lbl_8038AC20;

extern s32 fn_8017528C(void);
extern s32 fn_80141898(s32);
extern void fn_801891D4(s32, f32, f32, f32, f32, f32, f32);
extern void fn_80189314(u32, u32, u32, u32);
extern void fn_801818A4(void);
extern u32 fn_801767B4(u32 *, u32, u32);

typedef struct {
    s32 start;
    s32 end;
} Time;

u32 fn_8015FEC0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    Time t;
    s32 temp_r3;
    void *__restrict temp_r31;

    temp_r3 = fn_8017528C();
    t.start = temp_r3;
    temp_r31 = lbl_803869E0;
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x18) != 0) {
        fn_801891D4(fn_80141898((u32) temp_r3) == 0, lbl_8038AC10, lbl_8038AC10, (f32) M2C_FIELD(temp_r31, u16 *, 4), (f32) M2C_FIELD(temp_r31, u16 *, 8), lbl_8038AC10, lbl_8038AC14);
    } else {
        fn_801891D4(1, lbl_8038AC10, lbl_8038AC10, (f32) M2C_FIELD(temp_r31, u16 *, 4), (f32) M2C_FIELD(temp_r31, u16 *, 8), lbl_8038AC10, lbl_8038AC14);
    }
    fn_80189314(0, 0, (u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 8));
    fn_801818A4();
    t.end = fn_8017528C() - t.start;
    return fn_801767B4((u32 *) &t, 1, 1);
}
