#include "types.h"

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    u32 f28;
} Obj;

__declspec(section ".data") extern u8 lbl_802FA0B0;
extern f32 lbl_8038AD1C;
void fn_8015D660(u32);
void fn_8015D8DC(f32, f32, f32);

f32 fn_8016F410(Obj *arg0) {
    fn_8015D660(arg0->f28);
    fn_8015D8DC(arg0->f20, arg0->f24, lbl_8038AD1C);
    return -M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38);
}
