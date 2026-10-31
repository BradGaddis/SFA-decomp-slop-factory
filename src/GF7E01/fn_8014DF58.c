#include "types.h"

#define AT_ADDRESS(addr) : (addr)

typedef void (*DSPCallback)(void* task);
typedef struct DSPTaskInfo DSPTaskInfo;
struct DSPTaskInfo {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16* iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16* dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    DSPTaskInfo* next;
    DSPTaskInfo* prev;
    u64 t_context;
    u64 t_task;
};

typedef struct OSContext {
    char pad[0x2c8];
} OSContext;

volatile u16 __DSPRegs[16] AT_ADDRESS(0xCC005000);

extern DSPTaskInfo* lbl_80386884;
extern DSPTaskInfo* lbl_80386880;
extern DSPTaskInfo* lbl_8038687C;
extern DSPTaskInfo* lbl_80386874;
extern s32 lbl_80386870;

extern u32 fn_8014DCB8(void);
extern u32 fn_8014DCC8(void);
extern u32 fn_8014DCD8(void);
extern void fn_8014DCF0(u32 mail);
extern void fn_8014E37C(DSPTaskInfo* curr, DSPTaskInfo* next);
extern void fn_8014E748(DSPTaskInfo* task);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);

void fn_8014DF58(u16 intr, OSContext* context) {
    u8 unused[4];
    OSContext exceptionContext;
    u16 tmp;
    u32 mail;

    tmp = __DSPRegs[5];
    tmp = (tmp & ~0x28) | 0x80;
    __DSPRegs[5] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    while (fn_8014DCC8() == 0)
        ;

    mail = fn_8014DCD8();
    if ((lbl_80386884->flags & (1 << (31 - 0x1E))) && (mail + 0x232F0000) == 2)
        mail = 0xDCD10003;

    switch (mail) {
    case 0xDCD10000:
        lbl_80386884->state = 1;
        if (lbl_80386884->init_cb != 0)
            lbl_80386884->init_cb(lbl_80386884);
        break;
    case 0xDCD10001:
        lbl_80386884->state = 1;
        if (lbl_80386884->res_cb != 0)
            lbl_80386884->res_cb(lbl_80386884);
        break;
    case 0xDCD10002:
        if (lbl_80386870) {
            if (lbl_80386884 == lbl_80386874) {
                fn_8014DCF0(0xCDD10003);
                while (fn_8014DCB8() != 0)
                    ;
                lbl_80386874 = 0;
                lbl_80386870 = 0;

                if (lbl_80386884->res_cb != 0)
                    lbl_80386884->res_cb(lbl_80386884);
            } else {
                fn_8014DCF0(0xCDD10001);
                while (fn_8014DCB8() != 0)
                    ;
                fn_8014E37C(lbl_80386884, lbl_80386874);
                lbl_80386884->state = 2;
                lbl_80386884 = lbl_80386874;
                lbl_80386874 = 0;
                lbl_80386870 = 0;
            }
        } else {
            if (lbl_80386884->next == 0) {
                if (lbl_80386884 == lbl_80386880) {
                    fn_8014DCF0(0xCDD10003);
                    while (fn_8014DCB8() != 0)
                        ;
                    if (lbl_80386884->res_cb != 0)
                        lbl_80386884->res_cb(lbl_80386884);
                } else {
                    fn_8014DCF0(0xCDD10001);
                    while (fn_8014DCB8() != 0)
                        ;
                    fn_8014E37C(lbl_80386884, lbl_80386880);
                    lbl_80386884->state = 2;
                    lbl_80386884 = lbl_80386880;
                }
            } else {
                fn_8014DCF0(0xCDD10001);
                while (fn_8014DCB8() != 0)
                    ;
                fn_8014E37C(lbl_80386884, lbl_80386884->next);
                lbl_80386884->state = 2;
                lbl_80386884 = lbl_80386884->next;
            }
        }
        break;
    case 0xDCD10003:
        if (lbl_80386870) {
            if (lbl_80386884->done_cb != 0)
                lbl_80386884->done_cb(lbl_80386884);

            fn_8014DCF0(0xCDD10001);
            while (fn_8014DCB8() != 0)
                ;
            fn_8014E37C(0, lbl_80386874);
            fn_8014E748(lbl_80386884);
            lbl_80386884 = lbl_80386874;
            lbl_80386874 = 0;
            lbl_80386870 = 0;
        } else {
            if (lbl_80386884->next == 0) {
                if (lbl_80386884 == lbl_80386880) {
                    if (lbl_80386884->done_cb != 0)
                        lbl_80386884->done_cb(lbl_80386884);

                    fn_8014DCF0(0xCDD10002);
                    while (fn_8014DCB8() != 0)
                        ;
                    lbl_80386884->state = 3;
                    fn_8014E748(lbl_80386884);
                } else {
                    if (lbl_80386884->done_cb != 0)
                        lbl_80386884->done_cb(lbl_80386884);

                    fn_8014DCF0(0xCDD10001);
                    while (fn_8014DCB8() != 0)
                        ;
                    lbl_80386884->state = 3;
                    fn_8014E37C(0, lbl_80386880);
                    lbl_80386884 = lbl_80386880;
                    fn_8014E748(lbl_8038687C);
                }
            } else {
                if (lbl_80386884->done_cb != 0)
                    lbl_80386884->done_cb(lbl_80386884);

                fn_8014DCF0(0xCDD10001);
                while (fn_8014DCB8() != 0)
                    ;
                lbl_80386884->state = 3;
                fn_8014E37C(0, lbl_80386884->next);
                lbl_80386884 = lbl_80386884->next;
                fn_8014E748(lbl_80386884->prev);
            }
        }
        break;
    case 0xDCD10004:
        if (lbl_80386884->req_cb != 0)
            lbl_80386884->req_cb(lbl_80386884);
        break;
    default:
        break;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
