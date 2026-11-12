typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[12];
} Mtx43;

extern void PSVECNormalize(const Vec3* src, Vec3* dst);
extern void PSVECCrossProduct(const Vec3* a, const Vec3* b, Vec3* ab);

void fn_8013AE2C(Mtx43* dst, const Vec3* v, const Vec3* p, const Vec3* q) {
    Vec3 a;
    Vec3 b;
    Vec3 c;

    a.x = v->x - q->x;
    a.y = v->y - q->y;
    a.z = v->z - q->z;
    PSVECNormalize(&a, &a);
    PSVECCrossProduct(p, &a, &b);
    PSVECNormalize(&b, &b);
    PSVECCrossProduct(&a, &b, &c);

    dst->m[0] = b.x;
    dst->m[1] = b.y;
    dst->m[2] = b.z;
    dst->m[3] = -(v->x * b.x + v->y * b.y + v->z * b.z);
    dst->m[4] = c.x;
    dst->m[5] = c.y;
    dst->m[6] = c.z;
    dst->m[7] = -(v->x * c.x + v->y * c.y + v->z * c.z);
    dst->m[8] = a.x;
    dst->m[9] = a.y;
    dst->m[10] = a.z;
    dst->m[11] = -(v->x * a.x + v->y * a.y + v->z * a.z);
}
