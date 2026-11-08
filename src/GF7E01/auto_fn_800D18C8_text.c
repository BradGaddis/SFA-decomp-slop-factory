#include "types.h"
u32 fn_800D8FC8(void *, u32);
static inline u32 chk(u32 self) {
    u32 *p = M2C_FIELD(self, u32 **, 0);
    u32 r = 0;
    if ((p != NULL) && (*p == M2C_FIELD(self, u32 *, 4))) r = 1;
    return r;
}
static inline u32 *getobj(u32 self) {
    u8 ok = (u8)chk(self);
    if (ok != 0) return M2C_FIELD(self, u32 **, 0);
    return NULL;
}
u32 fn_800D18C8(u32 arg0, u32 arg1, s32 arg2) {
    u32 *obj;
    u8 ok;
    ok = chk(arg0);
    if ((ok & 0xFF) != 0) {
        obj = getobj(arg0);
        if (*(u16 *)(*(u32 *)(*(u32 *)((u8 *)obj + 0x38))) == 0x2A5) {
            obj = getobj(arg0);
            if (arg2 >= (s32) M2C_FIELD(obj, u8 *, 0x1D6)) return arg0;
            obj = getobj(arg0);
            return fn_800D8FC8((void *)(M2C_FIELD(obj, u32 *, 0x1D8) + (M2C_FIELD(obj, u16 *, 0x1D4) * arg2)), arg1);
        }
    }
    return arg0;
}
