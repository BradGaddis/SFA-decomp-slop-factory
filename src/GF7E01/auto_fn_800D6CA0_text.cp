#include "types.h"

typedef struct Unk800D6CA0_sub {
    char pad0[0x44];
    u16 unk44;
} Unk800D6CA0_sub;

class Unk800D6CA0_obj {
public:
    virtual u32 f0();
    virtual u32 f1();
    virtual u32 f2();
    Unk800D6CA0_sub *unk4;
    char pad8[4];
    f32 unkC;
};

extern "C" M2C_UNK fn_8016265C();
extern "C" u32 fn_8017528C();
extern "C" u32 fn_801884DC(u32, u32);
extern "C" void fn_80184CB0(u32, void *, void *, f32, f32, f32, f32);
extern u32 lbl_802D2878[];
extern u8 lbl_802FA1B0[];
extern u8 lbl_802FA1F0[];
extern s32 lbl_803861A8;
extern const f32 lbl_8038946C;

extern "C" u32 fn_800D6CA0(Unk800D6CA0_obj *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp8;
    u32 var_r3;

    var_r3 = fn_8017528C();
    lbl_802D2878[2 + lbl_802D2878[1] * 2] = var_r3;
    if ((u32) lbl_802D2878[0] == 0U) {
        if (!(arg0->unk4->unk44 & 0x2000)) {
            fn_8016265C();
        } else {
            sp8 = lbl_803861A8;
            fn_80184CB0(0U, (void *) &sp8, lbl_802D2878, lbl_8038946C,
                        lbl_8038946C, lbl_8038946C, lbl_8038946C);
        }
        if (arg0->f2() != 0U) {
            *(f32 *) &lbl_802FA1F0[0x2C] *= arg0->unkC;
            return fn_801884DC((u32) lbl_802FA1F0, 0U);
        }
        return fn_801884DC((u32) lbl_802FA1B0, 1U);
    }
    return var_r3;
}
