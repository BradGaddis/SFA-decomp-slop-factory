typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 key;
    u32 pay;
} rec;

void fn_80176D58(rec * __restrict lo, rec * __restrict hi) {
    rec *self = lo;
    s32 n;

    if (self >= hi) {
        return;
    }
    n = (s32) (hi - self);
    if (n <= 0x14) {
        register u32 c;
        rec *q;

  c = (u32) ((u8 *) (q + 1) - (u8 *) self) >> 3;
         q = hi - 1;
        if (q >= self) {
            for (; c != 0; c--) {
                f32 k;
                u32 v;
                rec *i;

                k = q->key;
                v = q->pay;
                i = q + 1;
                while (i->key < k && i <= hi) {
                    i[-1].key = i->key;
                    i[-1].pay = i->pay;
                    i++;
                }
                i[-1].key = k;
                q--;
                i[-1].pay = v;
            }
        }
    } else {
        rec *i;
        rec *j;
        f32 piv;

        piv = self[n / 2 + 1].key;
        i = self;
        j = hi;
        for (;;) {
            f32 tk;
            u32 tv;

            while (i->key < piv) {
                i++;
            }
            while (j->key > piv) {
                j--;
            }
            if (i >= j) {
                break;
            }
            tk = i->key;
            tv = i->pay;
            i->key = j->key;
            i->pay = j->pay;
            j->key = tk;
            j->pay = tv;
            i++;
            j--;
        }
        fn_80176D58(self, i - 1);
        fn_80176D58(i, hi);
    }
}
