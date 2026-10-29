#include <dolphin.h>
#include <dolphin/dsp.h>
#include <dolphin/ax.h>

/* AXOut.c private data: __AXOutBuffer[3][320], __AXOutSBuffer[160],
   __AXDramImage[8192], __AXDSPTask, laid out in one .bss block. */
typedef struct AXOutData {
    u8 outBuffer[3][320 * 2];
    u8 outSBuffer[160 * 4];
    u8 dramImage[0x2000 * 2];
    DSPTaskInfo task;
} AXOutData;

extern AXOutData lbl_802E1D40;
extern u8 lbl_80266900[];
extern u16 lbl_80385870;
extern volatile int lbl_803867F4;
extern volatile int lbl_803867F8;
extern OSThreadQueue lbl_80386800;

extern void fn_801471F0(void* task);
extern void fn_801471FC(void* task);
extern void fn_80147254(void* task);
extern BOOL fn_8014DDC8(void);
extern void fn_8014DD04(void);
extern void fn_8014DDD0(DSPTaskInfo* task);

void fn_80147280(void) {
    AXOutData* work;

    work = &lbl_802E1D40;
    work->task.iram_mmem_addr = (u16*)lbl_80266900;
    work->task.iram_length = lbl_80385870;
    work->task.iram_addr = 0;
    work->task.dram_mmem_addr = (u16*)work->dramImage;
    work->task.dram_length = 0x2000;
    work->task.dram_addr = 0;
    work->task.dsp_init_vector = 0x10;
    work->task.dsp_resume_vector = 0x30;
    work->task.init_cb = fn_801471F0;
    work->task.res_cb = fn_801471FC;
    work->task.done_cb = fn_80147254;
    work->task.req_cb = NULL;
    work->task.priority = 0;
    lbl_803867F4 = 0;
    lbl_803867F8 = 0;

    OSInitThreadQueue(&lbl_80386800);
    if (fn_8014DDC8() == 0) {
        fn_8014DD04();
    }

    fn_8014DDD0(&work->task);
    do {} while (lbl_803867F4 == 0);
}
