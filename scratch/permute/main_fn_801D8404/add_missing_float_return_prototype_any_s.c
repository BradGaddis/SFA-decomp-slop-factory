#include "types.h"

extern u64 fn_801DF824(void);
extern void fn_801DB1EC(void *o, s32 mode);
extern void fn_801D919C(void *o);
extern s32 fn_801D8054(void *o);
extern s32 fn_801DB158(void *o, s32 idx);
extern s32 fn_801D946C(void *o, s32 idx);
extern void fn_801DB198(void *o, s32 a, s32 b, s32 c, s32 d);
extern s32 fn_801D7B0C(void *o);
extern void fn_801DBD24(void *o, u64 delta);

void fn_801D8404(u8 *o) {
    s32 result;
    s32 state;
    u32 next;
    s32 r27;
    s32 r25;
    s32 r26;
    u64 start;
    u64 now;
    s32 v;

    state = *(u32 *)(o + 0x48);
    if ((u32)(state - 1) > 3) {
        return;
    }
    if (*(s32 *)(o + 0x44) == 0) {
        return;
    }
    *(u32 *)(o + 0x44) = 0;
    start = fn_801DF824();
    if ((u32)(state - 2) <= 1 || state == 4) {
        fn_801DB1EC(o, 2);
        fn_801D919C(o);
    }
    next = *(u32 *)(o + 0x48);
    switch (next) {
    case 1:
        v = *(s32 *)(o + 0x4c);
        switch (v) {
        case 2:
        case 3:
        case 4:
        case 6:
            next = 2;
            break;
        }
        break;
    case 2:
        /* add `extern f32 fn_801D8054(s32);` at file scope if retail shows a bare `bl` with no conversion */
        next = fn_801D8054(o);
        break;
    case 3:
        result = next;
        v = *(s32 *)(o + 0x4c);
        switch (v) {
        case 2:
            result = 2;
            break;
        case 3:
            result = 3;
            break;
        case 4:
        case 6:
            {
                s32 a18;
                s32 cond;
                if (*(s32 *)(o + 0xa3c) == 0) {
                    cond = 1;
                } else {
                    a18 = *(s32 *)(o + 0xa18);
                    if (a18 == 0) {
                        cond = 1;
                    } else if (*(s32 *)(o + 0xfd8) != 0) {
                        cond = 1;
                    } else if (*(s32 *)(o + 0xff4) >= *(s32 *)(o + 0xab8)) {
                        cond = 1;
                    } else {
                        if (*(s32 *)(o + 0xa1c) == 0 && a18 == 0) {
                            r27 = 1;
                        } else {
                            r27 = 0;
                            r25 = fn_801DB158(o, 6);
                            r26 = fn_801DB158(o, 7);
                            switch (fn_801D946C(o, 0x19)) {
                            case 0:
                                r27 = r26 & r25;
                                break;
                            case 1:
                                r27 = r26;
                                break;
                            case 2:
                                r27 = r25;
                                break;
                            case 3:
                                r27 = r26 | r25;
                                break;
                            }
                        }
                        if (r27 != 0) {
                            cond = 1;
                        } else {
                            cond = 0;
                        }
                    }
                }
                if (cond != 0) {
                    fn_801DB198(o, 7, 6, 0, 0);
                    result = 4;
                }
            }
            break;
        }
        next = result;
        break;
    case 4:
        next = fn_801D7B0C(o);
        break;
    case 0:
        next = *(u32 *)(o + 0x48);
        break;
    case 5:
        next = *(u32 *)(o + 0x48);
        break;
    case 6:
        next = *(u32 *)(o + 0x48);
        break;
    }
    *(u32 *)(o + 0x48) = next;
    now = fn_801DF824();
    fn_801DBD24(o + 0x3578, now - start);
}
