#include "types.h"

typedef struct Obj {
    u32          field_0;   /* 0x00 */
    u8           pad_04[1]; /* 0x04 */
    u8           flags;     /* 0x05 */
    u8           pad_06[0x7A]; /* 0x06 */
    f32          x;         /* 0x80 */
    f32          y;         /* 0x84 */
    f32          z;         /* 0x88 */
    u8           pad_8C[0x64]; /* 0x8C */
    struct Obj  *next;      /* 0xF0 */
} Obj;

typedef struct Slot {
    Obj  *obj;              /* 0x00 */
    u32   id;               /* 0x04 */
    u8    pad_08[0x40];     /* 0x08 */
} Slot;

typedef struct Table {
    Slot  slot[4];          /* 0x000 */
    u8    pad_120[0x32];    /* 0x120 */
    u8    flags;            /* 0x152 */
} Table;

extern Table lbl_802A2B60;

u32 fn_8001DA20(u32 arg0, u32 arg1) {
    Obj *var_r7;

    if ((s32)arg0 < 0) goto fail;
    if ((s32)arg0 < 4) goto body;
fail:
    var_r7 = 0;
    goto done;
body:
    if (lbl_802A2B60.flags & (1 << arg0)) goto have;
    var_r7 = 0;
    goto done;
have:
    var_r7 = lbl_802A2B60.slot[arg0].obj;
    if (var_r7 != 0 && var_r7->field_0 == lbl_802A2B60.slot[arg0].id) {

    } else {
        var_r7 = 0;
    }
    if (var_r7 != 0 && (var_r7->flags & 8)) {

    } else {
        var_r7 = 0;
    }
done:
    if (var_r7 == 0) {
        var_r7 = 0;
        goto tail;
    }
    if (var_r7->next == 0) goto tail;
    if (!(var_r7->next->flags & 8)) goto tail;
    var_r7 = var_r7->next;
tail:
    if (var_r7 != 0) {
        *(f32 *)arg1 = var_r7->x;
        *(f32 *)(arg1 + 4) = var_r7->y;
        *(f32 *)(arg1 + 8) = var_r7->z;
        return arg1;
    }
    return 0U;
}

u32 fn_8001DB04(u32 arg0) {
    Obj *var_r3;
    Obj *temp_r4;

    if ((s32)arg0 < 0) goto fail;
    if ((s32)arg0 < 4) goto body;
fail:
    var_r3 = 0;
    goto done;
body:
    if (lbl_802A2B60.flags & (1 << arg0)) goto have;
    var_r3 = 0;
    goto done;
have:
    var_r3 = lbl_802A2B60.slot[arg0].obj;
    if (var_r3 == 0 || var_r3->field_0 != lbl_802A2B60.slot[arg0].id) {
        var_r3 = 0;
    }
    if (var_r3 == 0 || !(var_r3->flags & 8)) {
        var_r3 = 0;
    }
done:
    if (var_r3 == 0) {
        return 0U;
    }
    temp_r4 = var_r3->next;
    if (temp_r4 == 0) {
        return (u32)var_r3;
    }
    if (!(temp_r4->flags & 8)) {
        return (u32)var_r3;
    }
    return (u32)temp_r4;
}

u32 fn_8001DBB8(u32 arg0) {
    Obj *var_r3;

    if ((s32)arg0 < 0) goto fail;
    if ((s32)arg0 < 4) goto body;
fail:
    return 0U;
body:
    if (lbl_802A2B60.flags & (1 << arg0)) goto have;
    return 0U;
have:
    var_r3 = lbl_802A2B60.slot[arg0].obj;
    if (var_r3 != 0 && var_r3->field_0 == lbl_802A2B60.slot[arg0].id) {

    } else {
        var_r3 = 0;
    }
    if (var_r3 != 0 && (var_r3->flags & 8)) {
        return (u32)var_r3;
    }
    return 0U;
}
