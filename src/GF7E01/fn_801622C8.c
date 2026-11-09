#include "types.h"

extern s32 fn_80169320(u32);
extern s32 fn_80164184(s32, s32, s32, s32, s32, s32, s32, f32);

void fn_801622C8(u32 handle, u32 count, u32 *ids, s32 a3, s32 a4, s32 a5, f32 f) {
    u8 *buf[100];
    u32 i;
    u8 *obj;
    u32 res;
    obj = (u8 *)fn_80169320(handle);
    for (i = 0; i < count; i++) {
        res = fn_80169320(*ids++);
        buf[i] = (u8 *)res;
        if (res == 0) {
            return;
        }
        buf[i] = buf[i] + 0x20;
    }
    fn_80164184((s32)obj, count, (s32)buf, a3, 0, a4, a5, f);
}
