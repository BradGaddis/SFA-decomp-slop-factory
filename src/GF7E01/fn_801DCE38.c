#include "types.h"

u32 fn_801DCE38(void *arg0, u32 arg1, s32 *arg2) {
    u8 *ptr;
    u8 *found;
    s32 state;
    s32 kind;
    s32 v;
    s32 v2;
    u32 group;
    u32 g;
    u8 b;
    s32 i;
    u8 *p;
    u8 id;

    *arg2 = -1;
    state = *(s32 *) arg0;
    ptr = *(u8 **) ((u8 *) arg0 + 4);
    if (state < 2) {
        v = 0;
        if (state < -1) {
            v = 1;
        }
    } else {
        v = 1;
    }
    if (v == 0) {
        v2 = 0;
    } else {
        kind = *(s32 *) ((u8 *) arg0 + 0xC);
        v = 0;
        if ((kind == 0x6B) || (kind >= 0x6E)) {
            v = 1;
        }
        if (v == 0) {
            v2 = 0;
        } else {
            v2 = 1;
        }
    }
    if (v2 == 0) {
        found = NULL;
    } else {
        found = NULL;
        id = (u8) arg1;
        for (i = 0; i < 0xD; i++) {
            p = ptr + 0x180;
            if (ptr[0x198] == id) {
                found = p;
                break;
            }
            p = ptr + 0x1C0;
            if (ptr[0x1D8] == id) {
                found = p;
                break;
            }
            ptr += 0x80;
        }
    }
    if (found == NULL) {
        return 0U;
    }
    group = (u8) arg1;
    if ((group >= 0xC0U) && (group <= 0xDFU)) {
        g = 0xC0;
    } else if ((group >= 0xE0U) && (group <= 0xEFU)) {
        g = 0xE0;
    } else if ((group == 0xBDU) || (group == 0xBFU)) {
        g = 0xBD;
    } else {
        g = 0;
    }
    if (g != 0xE0) {
        v = 0;
    } else {
        b = found[0x20];
        if (b > 1U) {
            v = 0;
        } else if (b == 0) {
            v = 0;
        } else {
            v = 1;
        }
    }
    if (v == 0) {
        return 0U;
    }
    *arg2 = found[0x25];
    if (*arg2 > 0x3F) {
        *arg2 = -1;
    }
    return 1U;
}
