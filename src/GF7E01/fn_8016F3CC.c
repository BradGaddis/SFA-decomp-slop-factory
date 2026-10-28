#include "types.h"

extern const f32 lbl_8038AD1C;
void fn_8015D660(u32);
void fn_8015D8DC(f32, f32, f32);

f32 fn_8016F3CC(u32 arg0) {
    fn_8015D660(*(u32 *)(arg0 + 0x28));
    fn_8015D8DC(*(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x24), lbl_8038AD1C);
    return *(f32 *)(arg0 + 8);
}
