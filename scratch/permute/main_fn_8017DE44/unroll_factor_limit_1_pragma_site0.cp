#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct TempObject {
    void *vtable;
    s32 unk04;
    u32 unk08;
    u16 unk0C;
    u16 unk0E;
    u32 unk10;
    u32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} TempObject;

typedef struct S_fn_8017DE44_0 {
    u8 pad_000[0xC];
    u8 *f_00C;
    u8 pad_010[0x3C];
    s16 f_04C;
} S_fn_8017DE44_0;

typedef struct S_fn_8017DE44_1 {
    u8 pad_000[0x64];
    u32 f_064;
    u32 f_068;
} S_fn_8017DE44_1;

extern "C" s32 fn_8017F3E0(s32, s32, s32, s32, s32);
extern "C" u8 *fn_8017C340(s32);
extern "C" void fn_8017D254(s32);
extern "C" u8 lbl_80295AFC[];
extern "C" u8 lbl_80295B6C[];

extern "C" u8 *fn_8017DE44(S_fn_8017DE44_0 *arg0, s32 arg1) {
    u8 *item;
    u8 *result;
    TempObject tmp;
    S_fn_8017DE44_1 *cfg;
    void **vtable;
    u32 rv;

    rv = (u32) fn_8017C340((s32) (arg0->f_00C + 0x70));
    item = (u8 *) rv;
    if (rv == 0U) {
        item = (u8 *) arg0 + 0x4C;
    }
    vtable = (void **) M2C_FIELD(item, void **, 0);
    if (((u32 (*)(void *)) vtable[9])(item) == 0U) {
        M2C_FIELD(item, s16 *, 0x20) = (s16) (M2C_FIELD(item, s16 *, 0x20) + 1);
        return item;
    }
    cfg = (S_fn_8017DE44_1 *) arg0->f_00C;
    if (cfg->f_064 <= cfg->f_068) {
        return (u8 *) 0;
    }
    tmp.vtable = lbl_80295B6C;
    tmp.unk04 = -1;
    tmp.unk0C = 0;
    tmp.unk0E = 0;
    tmp.unk18 = -1;
    tmp.unk1C = 0;
    tmp.unk20 = 0;
    tmp.vtable = lbl_80295AFC;
    tmp.unk24 = 0;
    result = (u8 *) fn_8017F3E0((s32) arg0->f_00C, arg1, (s32) &tmp, 0, -1);
    tmp.vtable = lbl_80295AFC;
    tmp.vtable = lbl_80295B6C;
    fn_8017D254((s32) result);
    vtable = (void **) M2C_FIELD(result, void **, 0);
    ((void (*)(void *, s32)) vtable[3])(result, arg1);
    M2C_FIELD(result, s16 *, 0x20) = (s16) (M2C_FIELD(result, s16 *, 0x20) + 1);
    return result;
}
