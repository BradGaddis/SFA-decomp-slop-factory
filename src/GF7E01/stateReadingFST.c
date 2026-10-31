/* stateReadingFST -- stateReadingFST (Dolphin SDK dvd.c, Apr 2005 release)
 * 0x8013CBAC..0x8013CC40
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

extern char lbl_803857FC[6]; /* __FILE__ "dvd.c" */
extern char lbl_802642EC[];   /* assert message */
extern void fn_8012FE48(const char* file, int line, const char* msg, ...);

extern void fn_8013BA04(void* addr, u32 length, u32 offset, DVDCBCallback callback);
extern void fn_8013CC40(u32 intType);

#define DVD_ASSERTMSGLINE(line, cond, msg) \
    ((cond) || (fn_8012FE48(lbl_803857FC, line, msg), 0))

void stateReadingFST(void) {
    lbl_80386640 = stateReadingFST;
    if (bootInfo_80386600->FSTMaxLength < BB2_802DE680.FSTLength) {
        fn_8012FE48(lbl_803857FC, 661, lbl_802642EC);
    }
    fn_8013BA04(bootInfo_80386600->FSTLocation,
                (BB2_802DE680.FSTLength + 0x1F) & 0xFFFFFFE0,
                BB2_802DE680.FSTPosition,
                (DVDCBCallback)fn_8013CC40);
}
