#include "m2c.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Holder {
    u8 pad00[4];
    Vec3 pos;
} Holder;

// Declarations only: unknown virtuals keep their observed slots.
class Obj {
public:
    virtual void unknown00();
    virtual void unknown04();
    virtual void unknown08();
    virtual void unknown0c();
    virtual void unknown10();
    virtual void unknown14();
    virtual void unknown18();
    virtual void unknown1c();
    virtual void unknown20();
    virtual void unknown24();
    virtual void unknown28();
    virtual void unknown2c();
    virtual void unknown30();
    virtual void unknown34();
    virtual void unknown38();
    virtual void unknown3c();
    virtual void unknown40();
    virtual s32 unknown44(); // Slot 0x44.

    u8 pad04[0x2c];
    Holder *f30;
    u8 pad34[0x58];
    u8 f8c[0x24];
    Vec3 fb0;
    u8 padbc[0xc];
    u16 fc8;
    u16 fca;
    u8 padcc[4];
    u8 fd0;
    u8 fd1;
    u8 padd2[0x5da - 0xd2];
    u8 f5da;
    u8 pad5db[0x6bb - 0x5db];
    u8 f6bb;
};

extern "C" {
u8 func_020917b4(void *);
u8 func_02093fd0(s32);
void func_02007f24(s32 *, double);
void func_0200c6d4(void *, s32, Vec3 *);
void func_01ffa6f8(void *, void *);
void func_01ffa958(Vec3 *, const void *, const Vec3 *);
void *func_02010c6c(void *a0, s32 a1, s32 a2, s32 a3, u8 a4, void *a5, s32 a6, s32 a7);
void func_020192d8(void *, void *);

extern const s16 data_020f88c4[];
extern M2C_UNK data_0210930c;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_xyz(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Rotates (x, z) of v about the Y axis by a using the sin/cos table, 20.12 rounding. */
static inline void vec_roty(Vec3 *v, u16 a) {
    s32 s = data_020f88c4[(a >> 4) * 2];
    s32 c = data_020f88c4[(a >> 4) * 2 + 1];
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 t;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    v->x = nx;
    t    = (s32) (((s64) x * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12) - t;
    v->z = t;
}

static inline void place_offset(Obj *obj, Vec3 *pos, double side) {
    s32 fwd;
    s32 lat;
    Vec3 v;
    func_02007f24(&fwd, 0.5);
    func_02007f24(&lat, side);
    vec_xyz(&v, lat, 0x5000, fwd);
    {
        const Vec3 *sv = &v;
        if (pos != sv) {
            pos->x = sv->x;
            pos->y = sv->y;
            pos->z = sv->z;
        }
    }
    vec_roty(pos, obj->fca);
    pos->x += obj->fb0.x;
    pos->y += obj->fb0.y;
    pos->z += obj->fb0.z;
}

static inline void add_local_offset(Obj *obj, Vec3 *pos, const Vec3 *off) {
    Vec3 tmp;
    if (obj->fd0 != 0) {
        obj->fd1 = 1;
        obj->fd0 = 0;
        func_01ffa6f8(obj->f8c, &obj->fc8);
    }
    func_01ffa958(&tmp, obj->f8c, off);
    pos->x += tmp.x;
    pos->y += tmp.y;
    pos->z += tmp.z;
}

void *func_02005854(Obj *obj, u8 arg1, s32 arg2, s32 mode, s32 arg4) {
    Vec3 pos;
    Vec3 off;
    s32 placed;
    void *result;
    s32 r;

    placed = 0;
    pos.x  = 0;
    pos.y  = 0;
    pos.z  = 0;
    if ((obj->f6bb >= 0x54 && obj->f6bb <= 0x63) || (u32) (obj->f6bb - 0x35) <= 1) {
        Holder *h = obj->f30;
        if (h != (Holder *) 0) {
            vec_set(&pos, &h->pos);
        } else {
            Vec3 *p = &obj->fb0;
            vec_set(&pos, p);
        }
    } else if (func_02093fd0(func_020917b4(&data_0210930c)) == 0x11) {
        switch (mode) {
            case 4:
                place_offset(obj, &pos, 1.25);
                break;
            case 5:
            default:
                place_offset(obj, &pos, -1.25);
                break;
        }
    } else {
        func_0200c6d4(obj, mode, &pos);
        placed = 1;
    }
    off.x = 0;
    off.y = 0xccc;
    off.z = 0x1000;
    add_local_offset(obj, &pos, &off);
    r      = obj->unknown44();
    result = func_02010c6c(obj, arg1, arg2, r, obj->f5da, &pos, arg4, placed == 0);
    if (result != (void *) 0) {
        func_020192d8(result, &obj->fb0);
    }
    return result;
}
}
