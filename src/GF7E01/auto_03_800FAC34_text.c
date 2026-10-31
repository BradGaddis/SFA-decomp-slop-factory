typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* FP constants are literals (retail register order); 100% with the units.json "rehome" postprocess. */
void fn_800FAC34(Vec3 *out, Vec3 *p0, Vec3 *p1, Vec3 *p2, f32 t) {
    f32 u, u2, t2;

    u = 1.0f - t;
    t2 = t * t;
    u2 = u * u;
    out->x = u2 * p0->x + p1->x * (2.0f * t * u) + t2 * p2->x;
    out->y = u2 * p0->y + p1->y * (2.0f * t * u) + t2 * p2->y;
    out->z = u2 * p0->z + p1->z * (2.0f * t * u) + t2 * p2->z;
}
