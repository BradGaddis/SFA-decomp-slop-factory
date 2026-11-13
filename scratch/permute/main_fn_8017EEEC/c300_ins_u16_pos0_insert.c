#include "types.h"

s32 fn_8017C50C(void);

s32 fn_8017EEEC(u8 *arg0, u32 arg1) {
    u16 s0;
    u32 **slot;
    u32 *node;
    u32 off = fn_8017C50C() * 4;

    *(u32 *)(arg0 + 0x18) = arg1;
    slot = (u32 **)(arg0 + (0x20 + off));
    goto test;
loop:
    if (arg1 > node[2]) {
        slot = (u32 **)node;
    } else {
        slot = (u32 **)(node + 1);
    }
test:
    node = *slot;
    if (arg1 != node[2]) {
        goto loop;
    }
    {
        u32 *sentinel = (u32 *)(arg0 + 0x10);
        u32 *n2;
        u32 *p;
        if (node == sentinel) {
            return 0;
        }
        n2 = (u32 *)node[0];
        if (n2 == sentinel) {
            *slot = (u32 *)node[1];
            goto out;
        }
        if ((u32 *)node[1] == sentinel) {
            *slot = n2;
            goto out;
        }
        p = node + 1;
        goto wtest;
wbody:
        p = n2;
wtest:
        n2 = (u32 *)*p;
        if (*(u32 *)n2 != (u32)sentinel) {
            goto wbody;
        }
        *p = n2[1];
        n2[0] = node[0];
        n2[1] = node[1];
        *slot = n2;
    }
out:
    node[0] = *(u32 *)(arg0 + 4);
    *(u32 *)(arg0 + 4) = (u32)node;
    *(u32 *)(arg0 + 0xC) = *(u32 *)(arg0 + 0xC) - 1;
    return 1;
}
