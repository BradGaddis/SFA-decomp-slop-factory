typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 count;        /* 0x803655F8 */
    u32 inited;       /* 0x803655FC */
    u32 num;          /* 0x80365600 */
    u32 size;         /* 0x80365604 */
    u32 base;         /* 0x80365608 */
    s32 tbl[0x60];    /* 0x8036560C */
    u8 _pad8[0x8];
} SfaArBlk;

extern SfaArBlk lbl_803655F8;
extern void *ARAlloc(u32);
extern void *memset(void *, int, u32);

void fn_801AD220(void)
{
    u16 s0;
    SfaArBlk *blk = &lbl_803655F8;
    u32 *p;
    u32 iVar1;
    u32 iVar3;
    u32 uVar2;
    register u32 n;

    if ((*blk).count == 0) {
        if (blk->inited == 0) {
            blk->num = 0x20;
            blk->size = 0x40000;
            blk->base = (u32)ARAlloc(0x40000);
        }
        memset(&blk->tbl, 0, 0x180);
        iVar1 = blk->base;
        uVar2 = blk->num;
        if (0 < uVar2) {
            p = (u32 *)&blk->tbl;
            iVar3 = 0;
            n = uVar2 >> 3;
            for (; n != 0; n--) {
                p[1] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[2] = 0x1000;
                p[4] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[5] = 0x1000;
                p[7] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[8] = 0x1000;
                p[10] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[11] = 0x1000;
                p[17] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[14] = 0x1000;
                p[16] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[17] = 0x1000;
                p[19] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[20] = 0x1000;
                p[22] = (iVar1 + iVar3) >> 1;
                iVar3 += 0x2000;
                p[23] = 0x1000;
                p += 0x18;
            }
            if ((uVar2 & 7) != 0) {
                *((s32 *) &n) = uVar2;
                n = n & 7;
                do {
                    p[1] = (iVar1 + iVar3) >> 1;
                    iVar3 += 0x2000;
                    p[2] = 0x1000;
                    p += 3;
                } while (--n);
            }
        }
    }
    blk->count++;
}
