#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_802A2B60[];
extern void* fn_8003D1D4(void* a, u32 b, u32 c, u32 d);
extern void fn_80028F78(void);
extern void fn_80028F64(void);

void fn_80028FCC(u32 id) {
    void* p;

    p = fn_8003D1D4(lbl_802B2900, id, 0xFFFFFFFF, 0x38);
    *(void**)(lbl_802A2B60 + 0x190) = p;
    if (p != NULL) {
        *(void**)((u8*)p + 0x20) = (void*)fn_80028F78;
        *(void**)(*(u8**)(lbl_802A2B60 + 0x190) + 0x28) = (void*)fn_80028F64;
    }
}
