/* fn_8013D608 -- cbForStateReadingFST inlined with stateTimeout/stateReadingFST
 * 0x8013D608..0x8013D6E0
 */
typedef unsigned int u32;
typedef int s32;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    DVDCBCallback callback;
    void* userData;
};

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void* FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

typedef struct OSBootInfo {
    char pad[0x38];
    void* FSTLocation;   /* 0x38 */
    u32 FSTMaxLength;    /* 0x3C */
} OSBootInfo;

extern OSBootInfo* bootInfo_80386600;
extern DVDBB2 BB2_802DE680;
extern void (*lbl_80386640)();
extern u32 lbl_8038662C;

extern char lbl_803857FC[6];   /* __FILE__ "dvd.c" */
extern char lbl_802642EC[];    /* assert message */
extern void fn_8012FE48(const char* file, int line, const char* msg, ...);

extern void __DVDStoreErrorCode(u32 error);
extern void DVDReset(void);
extern void cbForStateError_8013CCC0(u32 intType);
extern void fn_8013BA04(void* addr, u32 length, u32 offset, DVDCBCallback callback);
extern void stateReadingFST(void);
extern void fn_8013CC40(u32 intType);
extern void fn_8013BE8C(void (*cb)(u32));
extern void fn_8013CE7C(u32 intType);

void fn_8013D608(u32 intType) {
    if (intType == 16) {
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError_8013CCC0(0);
        return;
    }

    if (intType & 1) {
        lbl_8038662C = 0;

        lbl_80386640 = stateReadingFST;
        if (bootInfo_80386600->FSTMaxLength < BB2_802DE680.FSTLength) {
            fn_8012FE48(lbl_803857FC, 661, lbl_802642EC);
        }
        fn_8013BA04(bootInfo_80386600->FSTLocation,
                    (BB2_802DE680.FSTLength + 0x1F) & 0xFFFFFFE0,
                    BB2_802DE680.FSTPosition,
                    (DVDCBCallback)fn_8013CC40);
        return;
    }

    fn_8013BE8C(fn_8013CE7C);
}
