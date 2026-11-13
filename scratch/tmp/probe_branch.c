typedef float f32;

extern f32 zero;
extern f32 one;

void g01(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (len > zero) { o[0] = len; }
    else if (len < zero) { o[1] = one; }
    else { o[2] = 0.0f; }
}
void g02(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (len > zero) { o[0] = len; }
    else if (len >= zero) { o[2] = 0.0f; }
    else { o[1] = one; }
}
void g03(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (len > zero) { o[0] = len; }
    else if (!(len < zero)) { o[2] = 0.0f; }
    else { o[1] = one; }
}
void g04(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (!(len <= zero)) { o[0] = len; }
    else if (len < zero) { o[1] = one; }
    else { o[2] = 0.0f; }
}
void g05(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (len > zero) { o[0] = len; }
    else if (!(zero <= len)) { o[1] = one; }
    else { o[2] = 0.0f; }
}
void g06(f32 *o, f32 *in) {
    f32 len = in[0] * in[0];
    if (len > zero) { o[0] = len; }
    else if (zero <= len) { o[2] = 0.0f; }
    else { o[1] = one; }
}
