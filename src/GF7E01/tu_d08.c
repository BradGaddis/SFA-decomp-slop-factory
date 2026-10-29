#include "types.h"

/*
 * Dolphin SDK ar.c (ARAM size detection) and arq.c (ARAM DMA request queue)
 * share this translation unit: the shipped split object carries
 * __ARChecksize() followed by __ARQServiceQueueLo().
 *
 * The shipped dolphin headers include libc/stdio.h, which pulls <stdarg.h>
 * from a path this tree does not add, so the subset ar.c/arq.c need is
 * declared here. __DSPRegs must keep its AT_ADDRESS form: as a plain
 * cast constant mwcc rematerialises the base with lis/addi at every access
 * and never emits the sthu/lhzu register-pointer chains retail uses.
 */
volatile u16 __DSPRegs[] : (0xCC005000);   /* dolphin/hw_regs.h */

#define OSRoundUp32B(x)     (((u32)(x) + 32 - 1) & ~(32 - 1))
#define OS_BASE_UNCACHED    0xC0000000
#define OSPhysicalToUncached(paddr) ((void*)(u32)(OS_BASE_UNCACHED + (u32)(paddr)))

typedef void (*ARQCallback)(u32 pointerToARQRequest);

typedef struct ARQRequest {
    /* 0x00 */ struct ARQRequest *next;
    /* 0x04 */ u32 owner;
    /* 0x08 */ u32 type;
    /* 0x0C */ u32 priority;
    /* 0x10 */ u32 source;
    /* 0x14 */ u32 dest;
    /* 0x18 */ u32 length;
    /* 0x1C */ ARQCallback callback;
} ARQRequest;

extern void memset(void*, int, u32);
extern void DCFlushRange(void*, u32);
extern void DCInvalidateRange(void*, u32);

/* AR/ARQ state words owned by this translation unit. */
extern u32 lbl_8038673C; /* __AR_Size */
extern u32 lbl_80386740; /* __AR_InternalSize */
extern u32 lbl_80386744; /* __AR_ExpansionSize */
extern ARQRequest* lbl_80386760; /* __ARQRequestQueueLo */
extern ARQRequest* lbl_8038676C; /* __ARQRequestPendingLo */
extern ARQCallback lbl_80386774; /* __ARQCallbackLo */
extern u32 lbl_80386778; /* __ARQChunkSize */

/* ARStartDMA and PPCSync are separate split units. */
extern void fn_80144064(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length); /* ARStartDMA */
extern void fn_8012D470(void);                                                 /* PPCSync */

static inline void __ARWaitForDMA(void) {
    while (__DSPRegs[5] & 0x200);
}

static inline void __ARWriteDMA(u32 mmem_addr, u32 aram_addr, u32 length) {
	// Main mem address
	__DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
	__DSPRegs[17] = (u16)((__DSPRegs[17] & ~0xffe0) | (u16)(mmem_addr & 0xffff));

	// ARAM address
	__DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
	__DSPRegs[19] = (u16)((__DSPRegs[19] & ~0xffe0) | (u16)(aram_addr & 0xffff));

	// DMA buffer size
	__DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x8000);

	__DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
	__DSPRegs[21] = (u16)((__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff));

	__ARWaitForDMA();
    __DSPRegs[5] = (u16)((__DSPRegs[5] & ~0x88) | 0x20);
}

static inline void __ARReadDMA(u32 mmem_addr, u32 aram_addr, u32 length) {
	// Main mem address
	__DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
	__DSPRegs[17] = (u16)((__DSPRegs[17] & ~0xffe0) | (u16)(mmem_addr & 0xffff));

	// ARAM address
	__DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
	__DSPRegs[19] = (u16)((__DSPRegs[19] & ~0xffe0) | (u16)(aram_addr & 0xffff));

	// DMA buffer size
	__DSPRegs[20] = (u16)(__DSPRegs[20] | 0x8000);

	__DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
	__DSPRegs[21] = (u16)((__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff));

	__ARWaitForDMA();
    __DSPRegs[5] = (u16)((__DSPRegs[5] & ~0x88) | 0x20);
}

/* ar.c: __ARChecksize(), exported by the shipped build. */
void fn_801443A4(void) {
    u8 test_data_pad[63];
    u8 dummy_data_pad[63];
    u8 buffer_pad[63];
    u8 save_pad_1[63];
    u8 save_pad_2[63];
    u8 save_pad_3[63];
    u8 save_pad_4[63];
    u8 save_pad_5[63];
    u32* test_data;
    u32* dummy_data;
    u32* buffer;
    u32* save1;
    u32* save2;
    u32* save3;
    u32* save4;
    u32* save5;
    u16 ARAM_mode = 0;
    u32 ARAM_size = 0;
    u32 i;

    do {} while(!(__DSPRegs[11] & 1));

    ARAM_mode = 3;
    ARAM_size = lbl_80386740 = 0x1000000;
    __DSPRegs[9] = ((__DSPRegs[9] & 0xFFFFFFC0) | 3) | 0x20;

    test_data = (u32*)(OSRoundUp32B((u32)(test_data_pad)));
    dummy_data = (u32*)(OSRoundUp32B((u32)(dummy_data_pad)));
    buffer = (u32*)(OSRoundUp32B((u32)(buffer_pad)));

    save1 = (u32*)(OSRoundUp32B((u32)(save_pad_1)));
    save2 = (u32*)(OSRoundUp32B((u32)(save_pad_2)));
    save3 = (u32*)(OSRoundUp32B((u32)(save_pad_3)));
    save4 = (u32*)(OSRoundUp32B((u32)(save_pad_4)));
    save5 = (u32*)(OSRoundUp32B((u32)(save_pad_5)));

    for (i = 0; i < 8; i++) {
        *(test_data + i) = 0xDEADBEEF;
        *(dummy_data + i) = 0xBAD0BAD0;
    }

    DCFlushRange((void*)test_data, 0x20);
    DCFlushRange((void*)dummy_data, 0x20);

    lbl_80386744 = 0;

    DCInvalidateRange((void*)save1, 0x20);
    __ARReadDMA((u32)save1, ARAM_size + 0, 0x20);
    fn_8012D470();

    __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

    memset((void*)buffer, 0, 0x20);
    DCFlushRange((void*)buffer, 0x20);

    __ARReadDMA((u32)buffer, ARAM_size + 0x0000000, 0x20);
    fn_8012D470();

    if (buffer[0] == test_data[0]) {
        DCInvalidateRange((void*)save2, 0x20);
        __ARReadDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
        fn_8012D470();

        DCInvalidateRange((void*)save3, 0x20);
        __ARReadDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
        fn_8012D470();

        DCInvalidateRange((void*)save4, 0x20);
        __ARReadDMA((u32)save4, ARAM_size + 0x0000200, 0x20);
        fn_8012D470();

        DCInvalidateRange((void*)save5, 0x20);
        __ARReadDMA((u32)save5, ARAM_size + 0x0400000, 0x20);
        fn_8012D470();

        __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0200000, 0x20);
        __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

        memset((void*)buffer, 0, 0x20);
        DCFlushRange((void*)buffer, 0x20);

        __ARReadDMA((u32)buffer, ARAM_size + 0x0200000, 0x20);
        fn_8012D470();

        if (buffer[0] == test_data[0]) {
            __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);

            ARAM_mode |= 0 << 1;
            ARAM_size += 0x0200000;
            lbl_80386744 = 0x0200000;
        } else {
            __ARWriteDMA((u32)dummy_data, ARAM_size + 0x1000000, 0x20);
            __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

            memset((void*)buffer, 0, 0x20);
            DCFlushRange((void*)buffer, 0x20);

            __ARReadDMA((u32)buffer, ARAM_size + 0x1000000, 0x20);
            fn_8012D470();

            if (buffer[0] == test_data[0]) {
                __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);

                ARAM_mode |= 4 << 1;
                ARAM_size += 0x0400000;
                lbl_80386744 = 0x0400000;
            } else {
                __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0000200, 0x20);
                __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

                memset((void*)buffer, 0, 0x20);
                DCFlushRange((void*)buffer, 0x20);

                __ARReadDMA((u32)buffer, ARAM_size + 0x0000200, 0x20);
                fn_8012D470();

                if (buffer[0] == test_data[0]) {
                    __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                    __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                    __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);

                    ARAM_mode |= 8 << 1;
                    ARAM_size += 0x0800000;
                    lbl_80386744 = 0x0800000;
                } else {
                    __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0400000, 0x20);

                    __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

                    memset((void*)buffer, 0, 0x20);
                    DCFlushRange((void*)buffer, 0x20);

                    __ARReadDMA((u32)buffer, ARAM_size + 0x0400000, 0x20);
                    fn_8012D470();

                    if (buffer[0] == test_data[0]) {
                        __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((u32)save4, ARAM_size + 0x0000200, 0x20);

                        ARAM_mode |= 12 << 1;
                        ARAM_size += 0x1000000;
                        lbl_80386744 = 0x1000000;
                    } else {
                        __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((u32)save4, ARAM_size + 0x0000200, 0x20);
                        __ARWriteDMA((u32)save5, ARAM_size + 0x0400000, 0x20);

                        ARAM_mode |= 16 << 1;
                        ARAM_size += 0x2000000;
                        lbl_80386744 = 0x2000000;
                    }
                }
            }
        }

        __DSPRegs[9] = (u16)((__DSPRegs[9] & ~(0x07 | 0x38)) | ARAM_mode);
    }

    *(u32*)OSPhysicalToUncached(0x00D0) = ARAM_size;
    lbl_8038673C = ARAM_size;
}

/* arq.c: __ARQServiceQueueLo(), exported by the shipped build. */
void fn_80145B98(void) {
    if (lbl_8038676C == 0 && lbl_80386760) {
        lbl_8038676C = lbl_80386760;
        lbl_80386760 = lbl_80386760->next;
    }

    if (lbl_8038676C) {
        if (lbl_8038676C->length <= lbl_80386778) {
            if (lbl_8038676C->type == 0) {
                fn_80144064(lbl_8038676C->type, lbl_8038676C->source, lbl_8038676C->dest, lbl_8038676C->length);
            } else {
                fn_80144064(lbl_8038676C->type, lbl_8038676C->dest, lbl_8038676C->source, lbl_8038676C->length);
            }
            lbl_80386774 = lbl_8038676C->callback;
        } else if (lbl_8038676C->type == 0) {
            fn_80144064(lbl_8038676C->type, lbl_8038676C->source, lbl_8038676C->dest, lbl_80386778);
        } else {
            fn_80144064(lbl_8038676C->type, lbl_8038676C->dest, lbl_8038676C->source, lbl_80386778);
        }

        lbl_8038676C->length -= lbl_80386778;
        lbl_8038676C->source += lbl_80386778;
        lbl_8038676C->dest += lbl_80386778;
    }
}
