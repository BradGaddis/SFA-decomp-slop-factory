#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218E18;
__declspec(section ".data") extern M2C_UNK lbl_80218E44;
__declspec(section ".data") extern u8 lbl_80359B1C;

void fn_801A8084(u32, ...);
void fn_801A8198(void*);
void fn_801A8178(void*);

typedef s32 (*VFn)(u32, s32, void*);

 u32 fn_801A871C(u32 arg0) {
    M2C_UNK sp8;
    u8 *p;
    s32 i;
    u8 *found;
    s32 n;
    void *vt;
    s32 v0;
    s32 v1;
    s32 size;

    if (arg0 == 0) {
        fn_801A8084((u32)&lbl_80218E18);
        return 0;
    }
    fn_801A8198(&sp8);
    found = 0;
    p = &lbl_80359B1C;
    i = 0;
    for (n = 0x20; n != 0; n--) {
        if ((s8)*p == 0) {
            found = &lbl_80359B1C + i * 0x238;
            break;
        }
        p += 0x238;
        i++;
    }

    if (!found) {
        fn_801A8084((u32)&lbl_80218E44);
    } else {
        s32 guard;
        M2C_FIELD(found, u32*, 8) = arg0;
        M2C_FIELD(found, s8*, 1) = 0;
  v1 = ((VFn*)vt)[9](arg0, 1, vt);
         vt = *(void**)arg0;
        vt = *(void**)arg0;
        v0 = ((VFn*)vt)[9](arg0, 0, vt);
        size = v0 + v1;
        M2C_FIELD(found, s32*, 0x18) = size;
        guard = 0;
        M2C_FIELD(found, s32*, 0x14) = (M2C_FIELD(found, s32*, 0x18) * 8) / 10;
        if (guard < 0x10) {
            s32 z = 0;
            M2C_FIELD(found, s32*, 0x50) = z;
            M2C_FIELD(found, s32*, 0x70) = z;
            M2C_FIELD(found, s32*, 0x90) = z;
            M2C_FIELD(found, s32*, 0xB0) = z;
            M2C_FIELD(found, s32*, 0xD0) = z;
            M2C_FIELD(found, s32*, 0xF0) = z;
            M2C_FIELD(found, s32*, 0x110) = z;
            M2C_FIELD(found, s32*, 0x130) = z;
            M2C_FIELD(found, s32*, 0x150) = z;
            M2C_FIELD(found, s32*, 0x170) = z;
            M2C_FIELD(found, s32*, 0x190) = z;
            M2C_FIELD(found, s32*, 0x1B0) = z;
            M2C_FIELD(found, s32*, 0x1D0) = z;
            M2C_FIELD(found, s32*, 0x1F0) = z;
            M2C_FIELD(found, s32*, 0x210) = z;
            M2C_FIELD(found, s32*, 0x230) = z;
        }
        M2C_FIELD(found, s8*, 0) = 1;
    }
    fn_801A8178(&sp8);
    return (u32)found;
}
