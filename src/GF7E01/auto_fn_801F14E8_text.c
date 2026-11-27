#include "types.h"
typedef struct Fragment { u32 unk00; u32 unk04; u32 start; u32 size; } Fragment;
typedef struct FragmentInfo_80384CC0 { Fragment* list; u32 unk4; s32 unk8; } FragmentInfo_80384CC0;
typedef struct FragmentView { u32 unk00; u32 unk04; u32 unk08; u32 unk0C; u32 unk10; u32 unk14; u32 unk18; u32 unk1C; } FragmentView;
typedef struct Entry3 { u32 start; u32 end; s32 unk8; } Entry3;
typedef struct Out_801F14E8 { u32* unk00; u32 unk04; u32 unk08; u32 unk0C; u32 unk10; u32 unk14; } Out_801F14E8;
__declspec(section ".data") extern FragmentInfo_80384CC0 fragmentinfo_80384CC0;
void fn_801F14E8(u32 addr, Out_801F14E8* out) {
    Fragment* frag;
    volatile FragmentView view;
    Entry3* entry;
    u32 key;
    u32 end;
    s32 count;
    s32 lo;
    s32 hi;
    s32 mid;
    u16* tbl;
    u32* p4;
    u16* p2;

    out->unk00 = NULL;
    out->unk08 = 0;
    if (fragmentinfo_80384CC0.unk8 == 0)
        return;

    frag = fragmentinfo_80384CC0.list;
loop:
    if (frag->size == 0)
        return;
    if (addr < frag->start)
        goto next;
    if (addr >= frag->start + frag->size)
        goto next;

    view.unk00 = frag->unk00;
    view.unk04 = frag->unk04;
    view.unk08 = 0;
    view.unk0C = 0;
    view.unk10 = 0;
    view.unk14 = 0;
    view.unk18 = fragmentinfo_80384CC0.unk4;
    view.unk1C = fragmentinfo_80384CC0.unk8;
    goto done;
next:
    frag++;
    goto loop;
done:
    key = addr - view.unk08;
    out->unk0C = view.unk08;
    out->unk10 = view.unk10;
    out->unk14 = view.unk18;

    hi = (s32)(view.unk04 - view.unk00) / 12;
    lo = 0;
    while (lo <= hi) {
  entry = (Entry3*)(view.unk00 + mid * 12);
         mid = (lo + hi) / 2;
        if (key < entry->start) {
            hi = mid - 1;
            continue;
        }
        if (key > entry->start + (entry->end & ~1)) {
            lo = mid + 1;
            continue;
        }
        out->unk04 = view.unk08 + entry->start;
        if (entry->end & 1)
            tbl = (u16*)((u8*)entry + 8);
        else
            tbl = (u16*)(view.unk10 + entry->unk8);
        out->unk00 = (u32*)tbl;
        key = addr - entry->start;
        if (tbl[0] & 8) {
            p4 = (u32*)((u8*)tbl + 4);
            while (*p4 != 0) {
                end = *p4 + ((u16*)p4)[2] * 4;
                if (key >= *p4 && key <= end) {
                    out->unk08 = (u32)tbl + ((u16*)p4)[3];
                    break;
                }
                p4 += 2;
            }
        } else {
            p2 = (u16*)((u8*)tbl + 2);
            while (*p2 != 0) {
                if (key >= *p2 && key <= p2[1]) {
                    out->unk08 = (u32)tbl + p2[2];
                    break;
                }
                p2 += 3;
            }
        }
        break;
    }
}
