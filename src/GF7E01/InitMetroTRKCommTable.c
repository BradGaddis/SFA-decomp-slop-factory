#include "types.h"

extern char EndofProgramInstruction_162_8021C5A8[];

__declspec(section ".data") extern u8 TRK_Use_BBA;
__declspec(section ".data") extern u32 gDBCommTable[];

extern void OSReport(const char *fmt, ...);

extern int Hu_IsStub(void);
extern int AMC_IsStub(void);

extern void udp_cc_initialize(void);
extern void udp_cc_open(void);
extern void udp_cc_close(void);
extern void udp_cc_read(void);
extern void udp_cc_write(void);
extern void udp_cc_shutdown(void);
extern void udp_cc_peek(void);
extern void udp_cc_pre_continue(void);
extern void udp_cc_post_stop(void);

extern void gdev_cc_initialize(void);
extern void gdev_cc_open(void);
extern void gdev_cc_close(void);
extern void gdev_cc_read(void);
extern void gdev_cc_write(void);
extern void gdev_cc_shutdown(void);
extern void gdev_cc_peek(void);
extern void gdev_cc_pre_continue(void);
extern void gdev_cc_post_stop(void);
extern void gdev_cc_initinterrupts(void);

extern void ddh_cc_initialize(void);
extern void ddh_cc_open(void);
extern void ddh_cc_close(void);
extern void ddh_cc_read(void);
extern void ddh_cc_write(void);
extern void ddh_cc_shutdown(void);
extern void ddh_cc_peek(void);
extern void ddh_cc_pre_continue(void);
extern void ddh_cc_post_stop(void);
extern void ddh_cc_initinterrupts(void);

int InitMetroTRKCommTable(int hardware) {
    char *base = EndofProgramInstruction_162_8021C5A8;
    int result = 1;

    OSReport(base + 8, hardware);
    TRK_Use_BBA = 0;

    if (hardware == 2) {
        OSReport(base + 0x20);
        TRK_Use_BBA = 1;
        gDBCommTable[0] = (u32) udp_cc_initialize;
        gDBCommTable[6] = (u32) udp_cc_open;
        gDBCommTable[7] = (u32) udp_cc_close;
        gDBCommTable[4] = (u32) udp_cc_read;
        gDBCommTable[5] = (u32) udp_cc_write;
        gDBCommTable[2] = (u32) udp_cc_shutdown;
        gDBCommTable[3] = (u32) udp_cc_peek;
        gDBCommTable[8] = (u32) udp_cc_pre_continue;
        gDBCommTable[9] = (u32) udp_cc_post_stop;
        gDBCommTable[1] = 0;
        return 0;
    }

    if (hardware == 1) {
        OSReport(base + 0x38);
        result = Hu_IsStub();
        gDBCommTable[0] = (u32) gdev_cc_initialize;
        gDBCommTable[6] = (u32) gdev_cc_open;
        gDBCommTable[7] = (u32) gdev_cc_close;
        gDBCommTable[4] = (u32) gdev_cc_read;
        gDBCommTable[5] = (u32) gdev_cc_write;
        gDBCommTable[2] = (u32) gdev_cc_shutdown;
        gDBCommTable[3] = (u32) gdev_cc_peek;
        gDBCommTable[8] = (u32) gdev_cc_pre_continue;
        gDBCommTable[9] = (u32) gdev_cc_post_stop;
        gDBCommTable[1] = (u32) gdev_cc_initinterrupts;
    } else if (hardware == 0) {
        OSReport(base + 0x5C);
        result = AMC_IsStub();
        gDBCommTable[0] = (u32) ddh_cc_initialize;
        gDBCommTable[6] = (u32) ddh_cc_open;
        gDBCommTable[7] = (u32) ddh_cc_close;
        gDBCommTable[4] = (u32) ddh_cc_read;
        gDBCommTable[5] = (u32) ddh_cc_write;
        gDBCommTable[2] = (u32) ddh_cc_shutdown;
        gDBCommTable[3] = (u32) ddh_cc_peek;
        gDBCommTable[8] = (u32) ddh_cc_pre_continue;
        gDBCommTable[9] = (u32) ddh_cc_post_stop;
        gDBCommTable[1] = (u32) ddh_cc_initinterrupts;
    } else {
        OSReport(base + 0x80, hardware);
        OSReport(base + 0xAC);
        OSReport(base + 0xDC);
    }

    return result;
}
