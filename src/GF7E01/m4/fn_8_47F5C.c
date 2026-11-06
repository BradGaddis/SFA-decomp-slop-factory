#include "types.h"

extern void fn_8_47FF4(void *, void *);

void fn_8_47F5C(u8 *obj, u32 key) {
    u8 *next;
    u8 *it;
    u8 *head;
    u8 * volatile l1;
    u8 *l2;

    head = obj + 0x30;
    it = head;
    next = *(u8 **)(obj + 0x30);
    while (next) {
        if (*(u32 *)(next + 0xC) >= key) {
            it = next;
            next = *(u8 **)next;
        } else {
            next = *(u8 **)(next + 4);
        }
    }
    if (it == head || key < *(u32 *)(it + 0xC)) {
        it = head;
    }
    l1 = it;
    if (it != head) {
        *(s32 *)(*(u8 **)(obj + 0x28) + (*(s32 *)(it + 0x10) << 2)) = 0;
        l2 = it;
        fn_8_47FF4(obj + 0x2C, &l2);
    }
}
