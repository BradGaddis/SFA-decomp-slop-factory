typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 state;
    u32 ptr;
    u8 pad8[0x94 - 8];
    u8 area[0x10d4 - 0x94];
    u8 buf[0xe80];
} Ctx;

extern u8 lbl_803636A0[];
extern u8 lbl_80219A1C[];
void fn_801AD220(s32);
void *memset(void *, int, u32);

void fn_801ACED4(void) {
    Ctx *ctx = (Ctx *)lbl_803636A0;
    s32 v = *(s32 *)lbl_80219A1C;
    u32 b0;

    if ((v, ctx->state) == 0) {
        fn_801AD220(v);
        memset(ctx->buf, 0, 0xe80);
        ctx->ptr = (u32)ctx->area;
        ctx->ptr = (ctx->ptr + 0x1f) & ~0x1f;
    }
    ctx->state++;
}
