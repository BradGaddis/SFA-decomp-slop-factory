#include "types.h"

typedef struct {
    u32 w[10];
} Desc80042068;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Arg80042068;

extern u8 lbl_8020A470[];
extern const f32 lbl_80387620;
extern u32 fn_8003E14C(u32, void*, void*, int);
extern void* fn_8003E900(u32, u32);
extern u32 fn_8004227C(void*, u32, u32, u32, f32);

void fn_80042068(u32 arg0, u8* arg1, u32 arg2) {
    Desc80042068 desc;
    Arg80042068 sp;

    desc = *(Desc80042068*)lbl_8020A470;
    sp.unk0 = (u32)arg1;
    sp.unk4 = (u32)(arg1 + 0x80);
    sp.unk8 = (u32)(arg1 + 0x90);
    desc.w[1] = arg2;
    fn_8003E14C(arg0, &desc, &sp, 1);
    {
        void* temp_r3 = fn_8003E900(arg0, 0);
        if (temp_r3 != NULL) {
            fn_8004227C(temp_r3, 0, 0, 0, lbl_80387620);
        }
    }
    {
        void* temp_r3_2 = fn_8003E900(arg0, 1);
        if (temp_r3_2 != NULL) {
            fn_8004227C(temp_r3_2, 1, 0, 0, lbl_80387620);
        }
    }
}
