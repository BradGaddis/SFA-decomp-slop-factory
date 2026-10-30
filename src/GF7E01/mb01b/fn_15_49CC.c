#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);
extern s32 lbl_15_data_E4[];

void fn_15_49CC(u8 *self) {
    u8 *p;
    u8 buf[0x40] __attribute__((aligned(16)));

    p = *(u8 **)(self + 0x10);
    fn_8015D214(p + 0x40);
    fn_80011CCC(buf, *(u8 **)(p + 0x134) +
                          lbl_15_data_E4[*(u8 *)(self + 0x104)] * 0x30);
    fn_8015D974(buf);
    fn_8003D8A8(self + 0x40);
}
