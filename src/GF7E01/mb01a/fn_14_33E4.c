#include "types.h"
extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);
extern void fn_80025C58(void *);
extern u8 lbl_14_data_2BC[];
void fn_14_33E4(u8 *self) {
    u8 sp[0x40] __attribute__((aligned(16)));
    u8 *obj = *(u8 **)(self + 0x10);
    u8 *base = lbl_14_data_2BC + 2;
    s16 v;
    fn_8015D214(obj + 0x40);
    v = *(s16 *)(base + *(u32 *)(self + 0x100) * 0x78 + *(u32 *)(self + 0x104) * 0xA);
    fn_80011CCC(sp, *(u8 **)(obj + 0x140) + v * 0x30);
    fn_8015D974(sp);
    fn_8003D8A8(self + 0x40);
    if (*(u16 *)(self + 6) & 2) fn_80025C58(self);
}
