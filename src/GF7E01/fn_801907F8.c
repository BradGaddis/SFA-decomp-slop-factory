#include "types.h"

u32 fn_801907F8(u8 *arg0, s32 arg1) {
    u8 *entry;
    u8 *found;
    u8 *p;
    char *s;
    s32 i;
    u32 len;
    u32 var_r3;

    s = (char *) arg0 + 0x1400;
    entry = arg0 + M2C_FIELD(arg0, s32 *, 0x1600) * 0x28;
    fn_8019094C(arg0, arg1, 0, s);
    len = strlen(s);
    if (len == 0) {
        var_r3 = 0;
        goto done;
    }
    p = arg0;
    i = 0;
    while (i < M2C_FIELD(arg0, s32 *, 0x1600)) {
        if (fn_801FA700(p, s) == 0) {
            found = arg0 + i * 0x28;
            goto after;
        }
        p += 0x28;
        i++;
    }
    found = NULL;
after:
    if (found != NULL) {
        var_r3 = 1;
        goto done;
    }
    fn_801FA8E4(entry, s);
    M2C_FIELD(entry, s32 *, 0x20) = arg1;
    fn_8019094C(arg0, arg1, 1, s);
    if (s[0] != '=' || s[1] != 0) {
        var_r3 = 2;
        goto done;
    }
    M2C_FIELD(entry, s32 *, 0x24) = 0;
    for (;;) {
        if (fn_8019094C(arg0, arg1, M2C_FIELD(entry, s32 *, 0x24) + 2, s) == 0) {
            break;
        }
        M2C_FIELD(entry, s32 *, 0x24) = M2C_FIELD(entry, s32 *, 0x24) + 1;
    }
    M2C_FIELD(arg0, s32 *, 0x1600) = M2C_FIELD(arg0, s32 *, 0x1600) + 1;
    if (M2C_FIELD(arg0, s32 *, 0x1600) == 0x80) {
        exit(-1);
    }
    var_r3 = 0;
done:
    return var_r3;
}
