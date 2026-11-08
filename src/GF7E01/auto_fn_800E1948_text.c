#include "types.h"
extern void fn_800D6E74(void *);

#define GET(p) (*(u8 *)(*(u32 *)(p) + 6) != 0 ? *(u32 *)((u8 *)(p) + *(u8 *)(*(u32 *)(p) + 6)) : 0)

void fn_800E1948(u8 *arg0) {
    u8 *p = arg0 + 8;
    fn_800D6E74(p);
    while (GET(p) != 0) {
        fn_800D6E74((void *)GET(p));
    }
}
