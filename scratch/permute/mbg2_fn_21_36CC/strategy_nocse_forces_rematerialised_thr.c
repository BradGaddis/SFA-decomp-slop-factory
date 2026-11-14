#include "types.h"

void DCFlushRangeNoSync(u32, u32);

/*
 * Expand the packed per-entry bitstreams of the MBG model into the two
 * texel images the draw code uploads.
 *
 * arg0 is the model: +0x8 width, +0xC packed data base, +0xA00/+0xAA0/+0xAB0
 * are addressed relative to each 0x20-byte entry at +0xAB8 (0xEC entries),
 * and the images live at +0x31A0 (0x4800 bytes) and +0x79A0 (0x1400 bytes).
 * arg1 selects the short limit (9) or the full one (0x7FFF).
 *
 * Each entry carries a bit offset at +0xABB, a second one at +0xABC and the
 * flags byte at +0xAB8; each of the 0x22 steps either consumes a packed
 * descriptor in place (non-negative) or follows it as a pointer to the
 * compressed stream (GameCube RAM is 0x8xxxxxxx, so a pointer reads as a
 * negative s32).  acc folds two 2-bit indices into one byte, which is only
 * written on odd steps.
 */
void fn_21_36CC(u8 *arg0, u32 arg1) {
    u32 limit;
    u32 w;
    u32 xv;
    u32 acc;
    u32 i;
    u32 n;
    u32 q;
    u32 s;
    u8 *e;

    limit = 0x7FFF;
    if (arg1 != 0) {
        limit = 9;
    }
    w = *(u32 *) (arg0 + 8);
    xv = (w > 0x100000) ? 0x80 : (w >> 13);

    e = arg0 + 0x100;  /* entry i, 0x20 bytes apart, starting at 0xAB8 */
    q = 0x40;
    s = 0x20;
    for (i = 8; i < 0xEC; i++, e += 0x20, q += 8, s += 4) {
        u32 c3 = e[0xABB];  /* bit offset */
        u32 c4 = e[0xABC];  /* second bit offset */
        u8 *tbl = e + 0xAB0;
        u32 bo = c3;
        u32 pos = c3 >> 3;  /* byte offset */
        u32 m = xv & -(s32) ((c4 >> 2) & 1);
        u32 oa = 0;
        u32 ob = 0;
        u32 oc = 0;
        u8 *A = arg0 + (q & 0x18) + (i >> 2) * 0x120;  /* image at +0x31A0 */
        u8 *B = arg0 + (s & 0x1C) + (i >> 3) * 0xA0;   /* image at +0x79A0 */

        for (n = 0; n < 0x22; n++, bo += 8, pos++, oa += 2, ob += 8, oc += 4) {
            s32 d;
            u32 v;
            u32 b;
            u32 t;
            u32 o;

            if (n == limit) {
                tbl -= 8;
            }
            d = *(s32 *) (e + 0xAA0 + ((bo >> 6) & 4));
            keep the source, add -opt nocse so 0 is reloaded per chain {
                acc <<= 4;
                v = (d >> 8) & 0xFF;
                acc = (acc & 0xFFFFFFFC) | (d & 3);
            } else {
                v = *(u8 *) (d + ((c4 << 2) & 0x3E0) + (pos & 0x1F));
                acc <<= 4;
                acc = (acc & 0xFFFFFFFC)
                    | (((s32) (*(u8 *) (d + 0x3C0 + ((c4 >> 2) & 0x38) + ((bo >> 5) & 7)))
                         >> ((pos & 2) | ((c4 >> 2) & 4))) & 3);
            }
            t = n & 1;
            b = tbl[((e[0xAB8] >> 2) & 4) | ((v >> 6) & 3)];
            o = (oa & 6) + (ob & 0x1E0);
            A[0x31A0 + o] = (u8) ((((b & 1) << 6) | (v & 0x3F)) - t);
            A[0x31A1 + o] = (u8) ((b >> 1) ^ m);
            if (t != 0) {
                B[0x79A0 + (((n >> 1) & 3) + (oc & 0xE0))] = (u8) acc;
            }
        }
    }

    DCFlushRangeNoSync((u32) (arg0 + 0x31A0), 0x4800);
    DCFlushRangeNoSync((u32) (arg0 + 0x79A0), 0x1400);
}
