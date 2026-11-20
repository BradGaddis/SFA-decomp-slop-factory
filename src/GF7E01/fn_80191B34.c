#include "types.h"

typedef struct SndEntry {
    void *obj; s32 field04; s32 field08; s32 field0C; s32 field10; s32 field14; s32 field18; s32 field1C;
    s32 field20; s32 field24; s32 field28; s32 field2C; s32 field30; s32 field34; s32 field38; s32 field3C;
    u16 field40; u16 pad42; u16 field44; u16 pad46; u16 field48; u16 pad4A; u16 field4C; u16 pad4E;
    u16 field50; u16 pad52; u16 field54; u16 pad56; u16 field58; u16 pad5A; u16 field5C; u16 pad5E;
    u16 field60; u16 pad62; u16 field64;
} SndEntry;

typedef struct SndObj {
    u8 pad0[0x18];
    s32 index;
    s32 field1C;
    u8 pad20[0x124];
    u16 field144; u8 pad146[4];
    u16 field14A; s16 field14C; u16 field14E; s16 field150; u16 field152; s16 field154;
    u16 field156; s16 field158; u16 field15A; s16 field15C; u16 field15E; s16 field160;
    u16 field162; s16 field164; u16 field166; s16 field168; u16 field16A; s16 field16C;
    u8 pad16E[0x2E];
    u16 field19C; s16 field19E;
} SndObj;

extern u8 lbl_80295F00[];
extern u8 lbl_80296500[];
extern SndEntry lbl_80333EE8[];
extern s32 lbl_80386B00;
extern s32 lbl_80386B40;

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL);
void fn_801918BC(void *, s32, s32, s32, s32, s32, s32, s32);

void fn_80191B34(SndObj *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    SndEntry *entry;
    s32 sc;
    s32 mode;
    u16 var_r30;
    BOOL intr;
    s32 v;
    u16 val;
    u16 tmp;

    {
        s32 m = arg1 & 7;
        s32 a8 = arg8;
        s32 a9 = arg9;
        s32 idx = arg0->index;
        sc = idx * 0x68;
        entry = (SndEntry *)((u8 *)lbl_80333EE8 + sc);
        entry->obj = arg0;
        entry->field04 = m;
        entry->field08 = arg2;
        entry->field0C = arg3;
        entry->field10 = arg4;
        entry->field14 = arg5;
        entry->field18 = arg6;
        entry->field1C = arg7;
        entry->field20 = a8;
        entry->field24 = a9;
        fn_801918BC(entry, sc, arg2, arg3, arg4, arg5, arg6, arg7);
    }

    if (entry->field04 & 4) {
        entry->field40 = 0;
    } else {
        s32 f08 = entry->field08;
        s32 f20 = entry->field20;
        s32 r5 = (f08 * 255) / 904;
        if (r5 < -0xFF) {
            val = 0;
        } else if (r5 >= 0) {
            val = 0x7F00;
        } else {
            u8 b = *(u8 *)((u8 *)lbl_80295F00 + (f20 << 8) - r5);
            val = (u16)(((u16)b << 7) & 0xFF80);
        }
        entry->field40 = val;
    }

    var_r30 = 0;
    mode = lbl_80386B40;
    if (mode == 3) goto mode3;
    if (mode >= 3) goto tail;
    if (mode == 0) goto mode0;
    if (mode >= 0) goto mode12;
    goto tail;

mode0:
    v = entry->field1C + (entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field44 = val;
    v = entry->field1C + (entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field48 = val;
    v = entry->field1C + (entry->field34 - 0x1E + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field4C = val;
    if (entry->field04 & 1) {
        v = entry->field0C + (entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field0C + (entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field0C + (entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
    } else {
        v = entry->field1C + (entry->field0C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field1C + (entry->field0C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field1C + (entry->field0C + entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
    }
    if (entry->field04 & 2) {
        v = entry->field10 + (entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field5C = val;
        v = entry->field10 + (entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field60 = val;
        v = entry->field10 + (entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    } else {
        v = entry->field1C + (entry->field10 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field5C = val;
        v = entry->field1C + (entry->field10 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field60 = val;
        v = entry->field1C + (entry->field10 + entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    }
    goto tail;

mode12:
    v = entry->field1C + (entry->field28 + entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field44 = val;
    v = entry->field1C + (entry->field2C + entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field48 = val;
    v = entry->field1C + (entry->field34 - 0x1E + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field4C = val;
    if (entry->field04 & 1) {
        v = entry->field0C + (entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field0C + (entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field0C + (entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
    } else {
        v = entry->field1C + (entry->field0C + entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field1C + (entry->field0C + entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field1C + (entry->field0C + entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
    }
    if (entry->field04 & 2) {
        v = entry->field10 + (entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field5C = val;
        v = entry->field10 + (entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field60 = val;
        v = entry->field10 + (entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    } else {
        v = entry->field1C + (entry->field10 + entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field5C = val;
        v = entry->field1C + (entry->field10 + entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field60 = val;
        v = entry->field1C + (entry->field10 + entry->field34 - 0x1E + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    }
    goto tail;

mode3:
    v = entry->field1C + (entry->field28 + entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field44 = val;
    v = entry->field1C + (entry->field2C + entry->field30 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field48 = val;
    v = entry->field1C + (entry->field38 + entry->field34 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field5C = val;
    v = entry->field1C + (entry->field3C + entry->field34 + lbl_80386B00);
    if (v <= -0x388) val = 0; else if (v >= -0x14) val = 0x65AC; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
    entry->field60 = val;
    if (entry->field04 & 1) {
        v = entry->field0C + (entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field0C + (entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field0C + (entry->field38 + entry->field34 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
        v = entry->field0C + (entry->field3C + entry->field34 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    } else {
        v = entry->field1C + (entry->field0C + entry->field28 + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field50 = val;
        v = entry->field1C + (entry->field0C + entry->field2C + entry->field30 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field54 = val;
        v = entry->field1C + (entry->field0C + entry->field38 + entry->field34 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field58 = val;
        v = entry->field1C + (entry->field0C + entry->field3C + entry->field34 + lbl_80386B00);
        if (v <= -0x388) val = 0; else if (v >= -0x3C) val = 0x4026; else val = *(u16 *)(lbl_80296500 + 0x710 + v * 2);
        entry->field64 = val;
    }
    var_r30 |= 0x4000;
    goto tail;

tail:
    intr = OSDisableInterrupts();
    arg0->field19C = entry->field40;
    arg0->field19E = 0;

    tmp = entry->field44; arg0->field14A = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 1); arg0->field14C = 0;
    tmp = entry->field48; arg0->field14E = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 2); arg0->field150 = 0;
    tmp = entry->field50; arg0->field152 = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x10); arg0->field154 = 0;
    tmp = entry->field54; arg0->field156 = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x20); arg0->field158 = 0;
    tmp = entry->field5C; arg0->field15A = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x200); arg0->field15C = 0;
    tmp = entry->field60; arg0->field15E = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x400); arg0->field160 = 0;
    tmp = entry->field64; arg0->field162 = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x1000); arg0->field164 = 0;
    tmp = entry->field4C; arg0->field166 = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 4); arg0->field168 = 0;
    tmp = entry->field58; arg0->field16A = tmp; if ((u16)tmp != 0U) var_r30 = (u16)(var_r30 | 0x80); arg0->field16C = 0;

    arg0->field144 = var_r30;
    arg0->field1C |= 0x212;
    OSRestoreInterrupts(intr);
}
