import os

HEAD = '''#include "types.h"

u32 fn_801DCC9C(u8 *arg0, u32 arg1, s32 *arg2) {
    s32 f0;
    u8 *p;
    s32 i;
    u8 *res;
    s32 b1;
    s32 b3;
    s32 b2;
    u32 hi;
    s32 v;

    *arg2 = -1;
    f0 = *(s32 *) arg0;
    p = *(u8 **) (arg0 + 4);
    if (f0 < 2) {
        if (f0 < -1) {
            goto ones;
        }
        b1 = 0;
        goto done1;
    }
ones:
    b1 = 1;
done1:
    if (b1 == 0) {
        b2 = 0;
        goto done2;
    }
    b3 = 0;
    if ((*(s32 *) (arg0 + 0xC) == 0x6B) || (*(s32 *) (arg0 + 0xC) >= 0x6E)) {
        b3 = 1;
    }
    if (b3 == 0) {
        b2 = 0;
    } else {
        b2 = 1;
    }
done2:
    if (b2 == 0) {
        res = NULL;
        goto done3;
    }
    res = NULL;
LOOP
done3:
    if (res == NULL) {
        return 0;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        hi = 0xC0U;
    } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        hi = 0xE0U;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        hi = 0xBDU;
    } else {
        hi = 0U;
    }
    if (hi != 0xE0U) {
        v = 0;
    } else {
        v = res[0x20];
        if (v > 1) {
            v = 0;
        } else if (v == 0) {
            v = 0;
        } else {
            v = 1;
        }
    }
    if (v == 0) {
        return 0;
    }
    *arg2 = (s32) res[0x26];
    if (*arg2 > 0x3F) {
        *arg2 = -1;
    }
    return 1;
}
'''

BODY = '''        if (p[0x198] == (u8) arg1) {
            res = p + 0x180;
            break;
        }
        if (p[0x1D8] == (u8) arg1) {
            res = p + 0x1C0;
            break;
        }
        p += 0x80;'''

LOOPS = {
    "l_for_lt": "    for (i = 0; i < 13; i++) {\n" + BODY + "\n    }",
    "l_for_ne": "    for (i = 0; i != 13; i++) {\n" + BODY + "\n    }",
    "l_for_le": "    for (i = 0; i <= 12; i++) {\n" + BODY + "\n    }",
    "l_for_gt": "    for (i = 13; i != 0; i--) {\n" + BODY + "\n    }",
    "l_while": "    i = 0;\n    while (i < 13) {\n" + BODY + "\n        i++;\n    }",
    "l_while_ptr": "    i = 0;\n    while (i < 13) {\n" + BODY + "\n        i = i + 1;\n    }",
    "l_for_u": "    for (i = 0; (u32) i < 13U; i++) {\n" + BODY + "\n    }",
    "l_for_nobreak": "    for (i = 0; i < 13; i++) {\n        if (res == NULL) {\n            if (p[0x198] == (u8) arg1) {\n                res = p + 0x180;\n            } else if (p[0x1D8] == (u8) arg1) {\n                res = p + 0x1C0;\n            } else {\n                p += 0x80;\n            }\n        }\n    }",
}

d = "/var/home/brad/Projects/starfox-decomp-v5/scratch/work/w_lane119/lv"
os.makedirs(d, exist_ok=True)
for k, v in LOOPS.items():
    with open(os.path.join(d, k + ".c"), "w") as f:
        f.write(HEAD.replace("LOOP", v))
print("wrote", len(LOOPS))
