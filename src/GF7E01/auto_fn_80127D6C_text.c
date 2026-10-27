#include "types.h"

typedef struct Unk80127D6C_node {
    s32 unk0;
    char pad4[0x14];
    struct Unk80127D6C_node *unk18;
} Unk80127D6C_node;

typedef struct Unk80127D6C_arg {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
} Unk80127D6C_arg;

extern Unk80127D6C_node *lbl_80386468;
extern const f32 lbl_8038A920;
extern void fn_80127A98(Unk80127D6C_arg *);

void fn_80127D6C(void) {
    Unk80127D6C_arg sp8;
    Unk80127D6C_node *p;
    f32 temp_f31;
    s32 temp_r0;

    p = lbl_80386468;
    temp_f31 = lbl_8038A920;
    while (p != NULL) {
        sp8.unk0 = 3;
        temp_r0 = p->unk0;
        sp8.unk8 = temp_r0;
        sp8.unk4 = temp_r0;
        sp8.unkC = temp_f31;
        fn_80127A98(&sp8);
        p = p->unk18;
    }
}
