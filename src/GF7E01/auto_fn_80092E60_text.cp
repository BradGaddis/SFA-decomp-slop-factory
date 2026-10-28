#include "types.h"

typedef struct Blk {
    u32 v[4];
} Blk;

extern "C" {
extern "C" void fn_80011CCC(void *, u32);
extern "C" void fn_8015D214(void *);
extern "C" void fn_80166408(u32, u32);
extern "C" void fn_80162468(u32, void *, Blk *);
__declspec(section ".data") extern u8 lbl_802CD650[];
__declspec(section ".data") extern u32 lbl_802CAE80[];
__declspec(section ".data") extern u8 lbl_802CAFF0[];
extern s32 lbl_80385F64;
}

extern "C" s32 fn_80092E60(u32 arg0, s32 arg1, u32 arg2, Blk *arg3) {
    Blk blk;

    if (arg1 < 0) goto end;
    if (arg1 >= lbl_80385F64) goto end;
    fn_80011CCC(lbl_802CD650, arg2);
    fn_8015D214(lbl_802CD650);
    fn_80166408(arg0, lbl_802CAE80[arg1]);
    blk = *arg3;
    fn_80162468(arg0, lbl_802CAFF0, &blk);
end:
    return 0;
}
