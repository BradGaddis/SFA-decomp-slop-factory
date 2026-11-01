typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 m[3][3];
} Mtx;

void fn_80013160(Vec3 *out, const Vec3 *v, const Mtx *m) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * m->m[0][0] + y * m->m[0][1] + z * m->m[0][2];
    out->y = x * m->m[1][0] + y * m->m[1][1] + z * m->m[1][2];
    out->z = x * m->m[2][0] + y * m->m[2][1] + z * m->m[2][2];
}

void fn_800131C4(Vec3 *out, const Vec3 *v, const Mtx *m) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * m->m[0][0] + y * m->m[1][0] + z * m->m[2][0];
    out->y = x * m->m[0][1] + y * m->m[1][1] + z * m->m[2][1];
    out->z = x * m->m[0][2] + y * m->m[1][2] + z * m->m[2][2];
}
