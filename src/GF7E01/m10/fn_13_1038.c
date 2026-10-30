#include "types.h"

extern void fn_8001FB80(void *);
extern void fn_8015D214(void *);
extern void fn_8015D2A4(s32);
extern void fn_8015D25C(void *);

void fn_13_1038(u8 *p) {
    fn_8001FB80(p);
    fn_8015D214(p + 0x40);
    fn_8015D2A4(0xC000);
    fn_8015D25C(p + 0x40);
}
