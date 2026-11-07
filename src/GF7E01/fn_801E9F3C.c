#include "types.h"

typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad[3];
    u8 unk8;
    u8 pad2[0x37];
} Local801E;

extern u8 lbl_8021C270[];
extern void fn_801E9D3C(u32);
extern void SetUseSerialIO(s32);
extern void fn_801EDF88(void *, u32);
extern void *memset(void *, s32, u32);

s32 fn_801E9F3C(u8 *arg0) {
    u8 *base;
    u8 temp_r30;
    Local801E st;

    base = lbl_8021C270;
    temp_r30 = arg0[0x1C];
    if (arg0[0x18] == 1) {
        fn_801E9D3C((u32) (base + 0));
        if (temp_r30 != 0) {
            fn_801E9D3C((u32) (base + 0x20));
        } else {
            fn_801E9D3C((u32) (base + 0x28));
        }
        SetUseSerialIO(temp_r30);
    }
    memset(&st, 0, 0x40);
    st.unk4 = 0x80;
    st.unk0 = 0x40;
    st.unk8 = 0;
    fn_801EDF88(&st, 0x40);
    return 0;
}
