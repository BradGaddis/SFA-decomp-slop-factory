#include "types.h"

extern u8 lbl_80301848[];
extern u8 lbl_802FD048[];
extern const f64 lbl_8038AFA8;
extern const f32 lbl_8038AFB0;
extern const f32 lbl_8038AFB4;
extern const f32 lbl_8038AFB8;
extern const f64 lbl_8038AFC0;

extern s32 fn_8018CCF4(u32);
extern u32 OSDisableInterrupts(void);
 f64 fn_801FFD40(u32, u32, f64, f32);
extern void fn_80148BCC(void *, f32);
extern void OSRestoreInterrupts(u32);
 void fn_801944B8(u8 *);
extern s32 fn_8018CE38(u32, u32);

s32 fn_8018AD34(s16 arg0, u8 *arg1) {
    s32 idx;
    s32 fi;
    u32 old;
    u32 voice;
    f64 ret;
    s32 off;
    typedef union { u32 w[2]; f64 d; } Cvt;
    Cvt cvt;

    idx = (s32) *(u32 *) arg1;
    if ((idx < 0) || (idx >= 0x100)) { return 0x80000019U; }
    if (*(u32 *) (lbl_80301848 + idx * 4) == 0) { return 0x80000000U; }
    if (fn_8018CCF4(*(u32 *) (arg1 + 8)) != idx) { return 0x80000014U; }
    *(s16 *) (arg1 + 0x1C) = arg0;
    old = OSDisableInterrupts();
    voice = *(u32 *) (lbl_80301848 + idx * 4);
    if ((voice != 0) && ((*(u16 *) ((u8 *) voice + 0x1DE) != 0) || (*(u16 *) ((u8 *) voice + 0x1E0) != 0))) {
        off = idx * 0x48;
        cvt.w[0] = 0x43300000U;
        fi = (s32) arg0 + (s32) *(s16 *) (lbl_802FD048 + off + 0x32);
        cvt.w[1] = (u32) fi ^ 0x80000000U;
        ret = fn_801FFD40((u32) (lbl_802FD048 + off), (u32) (s16) arg0, lbl_8038AFA8, (f32) ((u32) fi ^ 0x80000000U) / lbl_8038AFB0 + (cvt.d - lbl_8038AFC0) * 0.0);
        voice = *(u32 *) (lbl_80301848 + idx * 4);
        fn_80148BCC((void *) voice, lbl_8038AFB4 * *(f32 *) (lbl_802FD048 + idx * 0x48 + 4) * (f32) ret / lbl_8038AFB8);
    }
    OSRestoreInterrupts(old);
    fn_801944B8(arg1);
    idx = fn_8018CE38(*(u32 *) (arg1 + 8), (u32) idx + 1);
    if (!(idx < 0)) {
    old = OSDisableInterrupts();
    voice = *(u32 *) (lbl_80301848 + idx * 4);
    if ((voice != 0) && ((*(u16 *) ((u8 *) voice + 0x1DE) != 0) || (*(u16 *) ((u8 *) voice + 0x1E0) != 0))) {
        off = idx * 0x48;
        cvt.w[0] = 0x43300000U;
        fi = (s32) arg0 + (s32) *(s16 *) (lbl_802FD048 + off + 0x32);
        cvt.w[1] = (u32) fi ^ 0x80000000U;
        ret = fn_801FFD40((u32) (lbl_802FD048 + off), (u32) (s16) arg0, lbl_8038AFA8, (f32) ((u32) fi ^ 0x80000000U) / lbl_8038AFB0 + (cvt.d - lbl_8038AFC0) * 0.0);
        voice = *(u32 *) (lbl_80301848 + idx * 4);
        fn_80148BCC((void *) voice, lbl_8038AFB4 * *(f32 *) (lbl_802FD048 + idx * 0x48 + 4) * (f32) ret / lbl_8038AFB8);
    }
    OSRestoreInterrupts(old);
    }
    return 0;
}
