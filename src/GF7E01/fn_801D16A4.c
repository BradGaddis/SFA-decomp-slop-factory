#include "types.h"

extern s32 fn_801D946C(void *, s32);
extern s32 fn_801D131C(u32, u32);
extern void *fn_801B788C(void);
extern s32 fn_801D12D8;
extern s32 fn_801CEB3C(s32, s32);
extern s32 fn_801B504C(void *, void *, u32);
extern void fn_801B7584(void *);
extern void fn_801B749C(void *, u32, s32);
extern s32 fn_801D7024(void);
__declspec(section ".data") extern M2C_UNK lbl_8036CE28;

typedef struct {
    u32 w[37];
    u8 _pad8[0x8];
} ZeroBlock;

u32 fn_801D16A4(void *arg0) {
    void *arg = arg0;
    s32 *info;
    void *obj;
    u32 block;
    ZeroBlock *zero;
    u32 *dst;
    s32 num;
    s32 stride;
    u32 limit;
    s32 i;
    s32 val;

    info = &lbl_8036CE28;
    if (fn_801D946C(arg, 5) == 0) {
        return 0U;
    }
    block = (u32)((u8 *)arg + 0x23A0);
    *(u32 *)((u8 *)arg + 0x1FB8) = block;
    i = fn_801D131C((u32)arg, block);
    if (i != 0) {
        return (u32)i;
    }
    obj = fn_801B788C();
    if (obj == NULL) {
        return (u32)fn_801CEB3C(0, -0xFFF0F6);
    }
    if (fn_801B504C(obj, &fn_801D12D8, (u32)arg) != 0) {
        fn_801B7584(obj);
        return (u32)fn_801CEB3C(0, -0xFFF0F5);
    }
    fn_801B749C(obj, 1, fn_801D946C(arg, 0));
    fn_801B749C(obj, 2, fn_801D946C(arg, 1));
    fn_801B749C(obj, 6, *(s32 *)((u8 *)arg + 0x38));
    *(void **)block = obj;
    if (fn_801D7024() == 0) goto done;
    limit = *(u32 *)((u8 *)info + 0xC);
    dst = (u32 *)(*(u32 *)((u8 *)arg + 0x1FB8) + 0xF80);
    stride = *(s32 *)((u8 *)info + 4);
    num = *(s32 *)((u8 *)info + 8);
    if (limit == 0 || num == 0 || stride == 0) {
        zero = (ZeroBlock *)dst;
        zero->w[0] = 0U;
        zero->w[1] = 0U;
        zero->w[2] = 0U;
        zero->w[3] = 0U;
        zero->w[4] = 0U;
        zero->w[5] = 0U;
        zero->w[6] = 0U;
        zero->w[7] = 0U;
        zero->w[8] = 0U;
        zero->w[9] = 0U;
        zero->w[10] = 0U;
        zero->w[11] = 0U;
        zero->w[12] = 0U;
        zero->w[13] = 0U;
        zero->w[14] = 0U;
        zero->w[15] = 0U;
        zero->w[16] = 0U;
        zero->w[17] = 0U;
        zero->w[18] = 0U;
        zero->w[19] = 0U;
        zero->w[20] = 0U;
        zero->w[21] = 0U;
        zero->w[22] = 0U;
        zero->w[23] = 0U;
        zero->w[24] = 0U;
        zero->w[25] = 0U;
        zero->w[26] = 0U;
        zero->w[27] = 0U;
        zero->w[28] = 0U;
        zero->w[29] = 0U;
        zero->w[30] = 0U;
        zero->w[31] = 0U;
        zero->w[32] = 0U;
        zero->w[33] = 0U;
        zero->w[34] = 0U;
        zero->w[35] = 0U;
        zero->w[36] = 0U;
        return 0U;
    }
    if (num < *(s32 *)((u8 *)arg + 0x2C) + 3) {
        return (u32)fn_801CEB3C((s32)arg, -0xFFF0E3);
    }
    dst[0] = limit;
    dst[1] = (u32)num;
    dst[2] = (u32)stride;
    dst[3] = limit;
    val = (s32)(limit + (u32)stride);
    dst[4] = 0U;
    num -= 1;
    i = 0;
    while (i < (num < 0x10 ? num : 0x10)) {
        dst[5] = (u32)val;
        val += stride;
        i += 1;
        dst[6] = 0U;
        dst += 2;
    }
done:
    return 0U;
}
