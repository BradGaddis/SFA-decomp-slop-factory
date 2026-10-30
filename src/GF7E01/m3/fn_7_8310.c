#include "types.h"
extern void fn_801781FC(u32, void *, u32);
extern void fn_8017A544(u32, u32, void *);
extern void *memcpy(void *, const void *, u32);
void fn_7_8310(u8 *arg0){
    s32 i;
    fn_801781FC(*(u32 *)(arg0 + 0x200), arg0 + 0x300, 0);
    fn_8017A544(*(u32 *)(arg0 + 0x204), *(u32 *)(arg0 + 0x200), arg0 + 0x300);
    for (i = 0; i < *(u16 *)(*(u32 *)(arg0 + 0x300) + 2); i++) {
        u8 *base = *(u8 **)(arg0 + 0x204);
        memcpy(base + i * 0x40, base + i * 0x80 + 0x40, 0x40);
    }
}
