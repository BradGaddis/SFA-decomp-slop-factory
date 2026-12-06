#include "types.h"

typedef struct ScriptCtx ScriptCtx;
typedef struct ScriptState ScriptState;

typedef void (*TaskFn)(u8 *, s32);
typedef void (*ValueFn)(s32, s32);
typedef void (*OneArgFn)(s32);

typedef struct ScriptCmd {
    u8 op;
    u8 flags;
    s16 index;
} ScriptCmd;

typedef struct CmdOffset {
    u8 op;
    u8 flags;
    u16 offset;
} CmdOffset;

typedef struct CmdCall2 {
    u8 op;
    u8 flags;
    s16 index;
    TaskFn fn;
} CmdCall2;

typedef struct CmdLoad8 {
    u8 op;
    u8 flags;
    s16 index;
    s16 offset;
    TaskFn fn;
} CmdLoad8;

typedef struct CmdLoad32 {
    u8 op;
    u8 flags;
    s16 index;
    ValueFn fn;
} CmdLoad32;

typedef struct CmdArray8 {
    u8 op;
    u8 flags;
    s16 offset;
    u16 count;
    u16 stride;
    TaskFn fn;
} CmdArray8;

typedef struct CmdValue2 {
    u8 op;
    u8 flags;
    s16 index;
    s32 offset;
    TaskFn fn;
} CmdValue2;

typedef struct CmdCond {
    u8 op;
    u8 flags;
    s16 cond;
    s16 index;
    s32 offset;
    TaskFn fn;
} CmdCond;

typedef struct CmdArray32 {
    u8 op;
    u8 flags;
    s16 index;
    s32 base;
    s32 count;
    s32 stride;
    TaskFn fn;
} CmdArray32;

typedef struct CmdOne {
    u8 op;
    u8 flags;
    s16 index;
    OneArgFn fn;
} CmdOne;

typedef struct CmdCondOne {
    u8 op;
    u8 flags;
    s16 cond;
    s16 index;
    OneArgFn fn;
} CmdCondOne;

typedef struct CmdNotify {
    u8 op;
    u8 flags;
    u16 offset;
} CmdNotify;

typedef struct ScriptObj {
    u32 id;
    u32 unk_4;
    OneArgFn fn;
} ScriptObj;

struct ScriptCtx {
    u8 unk_000[0x200];
    s32 vars[31];
    s32 unk_27C;
    s32 unk_280;
    s32 unk_284;
    u8 *data;
    u8 unk_28C[0x0C];
    u32 unk_298;
    u32 unk_29C;
};

struct ScriptState {
    u8 *base;
    u32 unk_4;
    u8 *cur;
};

extern ScriptObj *fn_801F10E0(ScriptCtx *, ScriptState *);
extern void fn_801F14E8(ScriptObj *, ScriptState *);
extern void fn_801EF760(void);

void fn_801F0BD4(ScriptCtx *ctx, ScriptState *state, u8 *stop) {
    ScriptCmd *cmd;
    ScriptObj *obj;
    u8 code;
    u8 *p;
    u32 value;
    s32 offset;
    s32 count;
    s32 stride;
    s8 byte;
    s16 word;

    for (;;) {
        cmd = (ScriptCmd *)state->cur;
        if (cmd == NULL) {
            fn_801F14E8(fn_801F10E0(ctx, state), state);
            if (state->base == NULL) {
                fn_801EF760();
            }
            if (((*(u16 *)state->base >> 4) & 1) != 0) {
                ctx->data = (u8 *)ctx->unk_27C;
            } else {
                ctx->data = (u8 *)ctx->unk_284;
            }
            continue;
        }
        code = cmd->op;
        switch (code & 0x7F) {
        case 1:
            state->cur = state->base + ((CmdOffset *)cmd)->offset;
            break;
        case 2:
            ((CmdCall2 *)cmd)->fn(ctx->data + cmd->index, -1);
            state->cur += 8;
            break;
        case 3:
            if (((s32)cmd->flags >> 7) != 0) {
                byte = (s8)ctx->vars[cmd->index];
            } else {
                byte = *(s8 *)(ctx->data + cmd->index);
            }
            if (byte != 0) {
                ((CmdLoad8 *)cmd)->fn(ctx->data + ((CmdLoad8 *)cmd)->offset, -1);
            }
            state->cur += 0xC;
            break;
        case 4:
            if (((s32)cmd->flags >> 7) != 0) {
                value = (u32)ctx->vars[cmd->index];
            } else {
                value = *(u32 *)(ctx->data + cmd->index);
            }
            ((CmdLoad32 *)cmd)->fn((s32)value, -1);
            state->cur += 8;
            break;
        case 5:
            count = ((CmdArray8 *)cmd)->count;
            stride = ((CmdArray8 *)cmd)->stride;
            p = ctx->data + ((CmdArray8 *)cmd)->offset + stride * count;
            while (count > 0) {
                p -= stride;
                ((CmdArray8 *)cmd)->fn(p, -1);
                count--;
            }
            state->cur += 0xC;
            break;
        case 6:
            if (((s32)cmd->flags >> 7) != 0) {
                value = (u32)ctx->vars[cmd->index];
            } else {
                value = *(u32 *)(ctx->data + cmd->index);
            }
            ((CmdValue2 *)cmd)->fn((u8 *)(value + ((CmdValue2 *)cmd)->offset), 0);
            state->cur += 0xC;
            break;
        case 7:
            if (((s32)cmd->flags >> 7) != 0) {
                value = (u32)ctx->vars[cmd->index];
            } else {
                value = *(u32 *)(ctx->data + cmd->index);
            }
            ((CmdValue2 *)cmd)->fn((u8 *)(value + ((CmdValue2 *)cmd)->offset), -1);
            state->cur += 0xC;
            break;
        case 8:
            if (((cmd->flags >> 6) & 1) != 0) {
                value = (u32)ctx->vars[((CmdCond *)cmd)->index];
            } else {
                value = *(u32 *)(ctx->data + ((CmdCond *)cmd)->index);
            }
            if (((s32)cmd->flags >> 7) != 0) {
                word = (s16)ctx->vars[((CmdCond *)cmd)->cond];
            } else {
                word = *(s16 *)(ctx->data + ((CmdCond *)cmd)->cond);
            }
            if (word != 0) {
                ((CmdCond *)cmd)->fn((u8 *)(value + ((CmdCond *)cmd)->offset), 0);
            }
            state->cur += 0x10;
            break;
        case 9:
            if (((s32)cmd->flags >> 7) != 0) {
                value = (u32)ctx->vars[cmd->index];
            } else {
                value = *(u32 *)(ctx->data + cmd->index);
            }
            count = ((CmdArray32 *)cmd)->count;
            stride = ((CmdArray32 *)cmd)->stride;
            p = (u8 *)(value + ((CmdArray32 *)cmd)->base + stride * count);
            while (count > 0) {
                p -= stride;
                ((CmdArray32 *)cmd)->fn(p, -1);
                count--;
            }
            state->cur += 0x14;
            break;
        case 10:
            if (((s32)cmd->flags >> 7) != 0) {
                value = (u32)ctx->vars[cmd->index];
            } else {
                value = *(u32 *)(ctx->data + cmd->index);
            }
            ((CmdOne *)cmd)->fn((s32)value);
            state->cur += 8;
            break;
        case 11:
            if (((cmd->flags >> 6) & 1) != 0) {
                value = (u32)ctx->vars[((CmdCondOne *)cmd)->index];
            } else {
                value = *(u32 *)(ctx->data + ((CmdCondOne *)cmd)->index);
            }
            if (((s32)cmd->flags >> 7) != 0) {
                byte = (s8)ctx->vars[((CmdCondOne *)cmd)->cond];
            } else {
                byte = *(s8 *)(ctx->data + ((CmdCondOne *)cmd)->cond);
            }
            if (byte != 0) {
                ((CmdCondOne *)cmd)->fn((s32)value);
            }
            state->cur += 0xC;
            break;
        case 12:
            if (stop == (u8 *)cmd) {
                return;
            }
            state->cur = (u8 *)cmd + 0xC;
            break;
        case 13:
            obj = (ScriptObj *)(ctx->data + cmd->index);
            if (obj->fn != NULL) {
                if (ctx->unk_298 == obj->id) {
                    ctx->unk_29C = (u32)obj->fn;
                } else {
                    obj->fn(-1);
                }
            }
            state->cur += 4;
            break;
        case 15:
            if (stop == (u8 *)cmd) {
                return;
            }
            state->cur = (u8 *)cmd + 0xC + ((CmdNotify *)cmd)->offset * 4;
            break;
        case 16:
            if (stop == (u8 *)cmd) {
                return;
            }
            state->cur = (u8 *)cmd + 0x10;
            break;
        default:
            fn_801EF760();
            break;
        }
        if ((code & 0x80) != 0) {
            state->cur = NULL;
        }
    }
}
