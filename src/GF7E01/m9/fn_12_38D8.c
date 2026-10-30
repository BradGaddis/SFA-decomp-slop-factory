#include "types.h"

extern void fn_8003D75C(void *);
extern void fn_80025C58(void *);
extern void fn_8015D1C4(void);
extern void fn_8003D8A8(void *);

void fn_12_38D8(u8 *arg0) {
    fn_8003D75C(arg0);
    if (*(u16 *) (arg0 + 6) & 2) {
        fn_80025C58(arg0);
    }
    fn_8015D1C4();
    fn_8003D8A8(arg0 + 0x230);
}
