#include <dolphin.h>
#include <dolphin/ax.h>

extern u16* lbl_803867C4;
extern u32 lbl_803867C8;
extern u32 lbl_803867CC;
extern u32 lbl_803867D0;
extern u16 lbl_80264EC0[];

extern u32 fn_80147730(void);
extern u32 fn_801485C0(void);
extern void fn_8014649C(u32* p);
extern void fn_801464D0(u32* p);
extern void fn_801464F0(u32* p);
extern void fn_8014650C(u32* p);
extern void fn_8014652C(u32* p);
extern void fn_8014654C(u32* p);
extern void fn_8014656C(u32* p);
extern void fn_801465A0(u32* p);
extern void fn_801465BC(u32* p);
extern void fn_801465D8(u32* p);

static inline void __AXWriteToCommandList(u16 data) {
    *lbl_803867C4 = data;
    lbl_803867C4++;
}

void fn_8014688C(void* sbuffer, void* buffer) {
    u32 data;
    u16* pCommandList;

    lbl_803867C8 = 0x1A9;
    pCommandList = lbl_803867C4;
    data = fn_80147730();
    __AXWriteToCommandList(0);
    __AXWriteToCommandList((u16)(data >> 0x10));
    __AXWriteToCommandList((u16)(data));
    lbl_803867C8 += 0x2E44;

    switch (lbl_803867D0) {
    case 0:
        __AXWriteToCommandList(7);
        __AXWriteToCommandList((u16)((u32)sbuffer >> 0x10));
        __AXWriteToCommandList((u16)((u32)sbuffer));
        lbl_803867C8 += 0x546;
        break;
    case 1:
        __AXWriteToCommandList(0x11);
        __AXWriteToCommandList((u16)((u32)sbuffer >> 0x10));
        __AXWriteToCommandList((u16)((u32)sbuffer));
        lbl_803867C8 += 0x5E6;
        break;
    case 2:
        break;
    }

    data = fn_801485C0();
    __AXWriteToCommandList(2);
    __AXWriteToCommandList((u16)(data >> 0x10));
    __AXWriteToCommandList((u16)data);
    __AXWriteToCommandList(3);

    if (lbl_803867D0 == 2) {
        fn_8014649C(&data);
        if (data != 0) {
            __AXWriteToCommandList(0x13);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_801464D0(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_801464F0(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_8014650C(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_8014652C(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_8014654C(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            lbl_803867C8 += 0xDED;
        }
        __AXWriteToCommandList(0x10);
        fn_801465BC(&data);
        __AXWriteToCommandList((u16)(data >> 0x10));
        __AXWriteToCommandList((u16)data);
        fn_801465D8(&data);
        __AXWriteToCommandList((u16)(data >> 0x10));
        __AXWriteToCommandList((u16)data);
        lbl_803867C8 += 0xDED;
    } else {
        fn_8014649C(&data);

        if (data != 0) {
            __AXWriteToCommandList(4);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_801464F0(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            lbl_803867C8 += 0xDED;
        }

        fn_8014656C(&data);
        if (data != 0) {
            __AXWriteToCommandList(5);
            lbl_803867C8 += 0xDED;
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
            fn_801465A0(&data);
            __AXWriteToCommandList((u16)(data >> 0x10));
            __AXWriteToCommandList((u16)data);
        }
    }

    if (lbl_803867CC) {
        __AXWriteToCommandList(0x12);
        __AXWriteToCommandList(0x8000);
        __AXWriteToCommandList(0xA);
        __AXWriteToCommandList((u32)lbl_80264EC0 >> 0x10);
        __AXWriteToCommandList((u32)lbl_80264EC0);
        lbl_803867C8 += 0xBB8;
    }

    __AXWriteToCommandList(0xE);
    __AXWriteToCommandList((u16)((u32)sbuffer >> 0x10));
    __AXWriteToCommandList((u16)((u32)sbuffer));
    __AXWriteToCommandList((u16)((u32)buffer >> 0x10));
    __AXWriteToCommandList((u16)((u32)buffer));
    lbl_803867C8 += 0x2710;
    __AXWriteToCommandList(0xF);
    lbl_803867C8 += 2;
    DCFlushRange(pCommandList, 0x300);
}
