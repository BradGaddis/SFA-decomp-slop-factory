#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    f32 unkC;
} Unk10;

extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern u32 fn_80160E14(void *, s32, void *);
extern void fn_80013454(void *, void *, u32);
extern f32 fn_80070C78(void *, f32, f32);

static inline f32 clamp(f32 x) {
    if (x < lbl_80387DEC) {
        return lbl_80387DEC;
    }
    if (x >= lbl_80387DE8) {
        return lbl_80387DEC;
    }
    if (x >= lbl_80387E14) {
        return lbl_80387E18 * (lbl_80387DE8 - x);
    }
    return lbl_80387DE8;
}

f32 fn_80070A88(void *arg0, u32 arg1, f32 farg0) {
    Unk10 sp20 __attribute__((aligned(16)));
    u8 sp10[0x10];
    f32 var_f1;

    if (fn_80160E14(arg0, -1, &sp20) != 0) {
        fn_80013454(sp10, &sp20, arg1);
        var_f1 = fn_80070C78(sp10, sp20.unkC, farg0);
        if (farg0 <= lbl_80387DEC && var_f1 >= lbl_80387DEC) {
            return lbl_80387DE8;
        }
        return clamp(var_f1);
    }
    return lbl_80387DEC;
}
