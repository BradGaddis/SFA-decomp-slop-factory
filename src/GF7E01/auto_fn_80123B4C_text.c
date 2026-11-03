typedef struct {
    float x, y, z;
} Vec;

extern unsigned char lbl_802DD3EC[];
extern const float lbl_8038A85C;
extern const float lbl_8038A860;
extern const float lbl_8038A864;
extern const float lbl_80385B08;
extern void fn_80066520(float*, short*, int, unsigned int);
extern float fn_800317AC(int, float, float, float);

float fn_80123B4C(int a, Vec* v, float t, short* p)
{
    short* q;
    float tt = t;
    float x = v->y;
    float buf[3];

    if ((q = p) == 0) {
        q = (short*)lbl_802DD3EC;
    }
    *q = -1;
    buf[0] = v->x;
    buf[1] = v->y;
    buf[2] = v->z;
    buf[1] = v->y + lbl_8038A85C;
    fn_80066520(buf, q, a, 0x20);
    if (*q >= 0) {
        float r = *(float*)(q + 12);
        if (r > tt) {
            x = fn_800317AC(0x44C, tt, r, lbl_8038A860);
        } else if (r < tt) {
            x = tt - lbl_8038A864 * lbl_80385B08;
            if (x < r) {
                x = r;
            }
        } else {
            x = r;
        }
        v->y = x;
    }
    return x;
}
