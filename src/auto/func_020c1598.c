#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct Sprite Sprite;
struct Sprite {
    u8 pad0[4];
    s32 slot;           /* 0x04 */
    u8 pad8[0x18];
    s32 width;          /* 0x20 */
    s32 height;         /* 0x24 */
    u16 sizeS;          /* 0x28 */
    u16 sizeT;          /* 0x2a */
    u8 pad2c[4];
    s32 hasPltt;        /* 0x30 */
    u32 texAddr;        /* 0x34 */
    u32 plttAddr;       /* 0x38 */
    u8 pad3c[8];
    s32 texFmt;         /* 0x44 */
    u8 pad48[8];
    Vec3 a;             /* 0x50 */
    Vec3 b;             /* 0x5c */
    u8 rotate;          /* 0x68 */
    u8 pad69[3];
    Sprite *next;       /* 0x6c */
};

typedef struct {
    u8 pad0[0x24];
    Vec3 offset;        /* 0x24 */
    u8 pad30[0x354];
    u32 flags;          /* 0x384 */
    u8 pad388[0xd];
    u8 customUv;        /* 0x395 */
    u8 pad396[0xa];
    s32 mtx[16];        /* 0x3a0 */
} Model;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;           /* 0x24 */
    Vec3 scale;         /* 0x30 */
    u8 pad3c[0xc];
    Model *model;       /* 0x48 */
    u8 pad4c[4];
    Sprite *sprite;     /* 0x50 */
    u8 pad54[0x28];
    s32 s0;             /* 0x7c */
    s32 s1;             /* 0x80 */
    s32 t0;             /* 0x84 */
    s32 t1;             /* 0x88 */
} Obj;

typedef struct Entry Entry;
struct Entry {
    Obj *obj;           /* 0x00 */
    u8 pad4[4];
    u16 attr;           /* 0x08 */
    u8 alpha;           /* 0x0a */
    u8 id;              /* 0x0b */
    Entry *next;        /* 0x0c */
};

typedef struct {
    Vec3 a;
    Vec3 b;
} Corners;

typedef struct {
    u8 pad0[0x7b4];
    s32 useSprites;     /* 0x7b4 */
    Sprite *sprites;    /* 0x7b8 */
    Sprite *spriteEnd;  /* 0x7bc */
    u8 pad7c0[0x518];
    s32 useEntries;     /* 0xcd8 */
    Entry *entries;     /* 0xcdc */
    Entry *entryEnd;    /* 0xce0 */
    u8 padce4[4];
    Corners corners[1]; /* 0xce8 */
} Ctx;

typedef struct {
    u8 pad0[0x3c];
    u16 angX;           /* 0x3c */
    u16 angY;           /* 0x3e */
} Cam;

/* NDS geometry engine command opcodes, modes, and fixed-point constants. */
enum {
    GE_OP_MTX_MODE       = 0x10,
    GE_OP_MTX_PUSH       = 0x11,
    GE_OP_MTX_POP        = 0x12,
    GE_OP_MTX_IDENTITY   = 0x15,
    GE_OP_MTX_LOAD_4x4   = 0x16,
    GE_OP_MTX_SCALE      = 0x1b,
    GE_OP_MTX_TRANS      = 0x1c,
    GE_OP_TEXCOORD       = 0x22,
    GE_OP_VTX_16         = 0x23,
    GE_OP_POLYGON_ATTR   = 0x29,
    GE_OP_TEXIMAGE_PARAM = 0x2a,
    GE_OP_PLTT_BASE      = 0x2b,
    GE_OP_DIF_AMB        = 0x30,
    GE_OP_SPE_EMI        = 0x31,
    GE_OP_BEGIN_VTXS     = 0x40,
    GE_OP_END_VTXS       = 0x41,

    MTX_MODE_POSVEC  = 2,
    MTX_MODE_TEXTURE = 3,
    GX_BEGIN_QUADS   = 1,
    GX_CULL_NONE     = 3,
    TEXGEN_TEXCOORD  = 0x40000000,
    TEXFMT_A3I5      = 1,
    TEXFMT_PLTT4     = 2,
    TEXFMT_A5I3      = 6,

    MODEL_FLAG_OFFSET = 0x10,
    MODEL_FLAG_MATRIX = 0x20000000,

    FX_HALF           = 0x800,
    FX_SHIFT          = 12,
    ENTLIST_COUNT_OFF = 0x2698
};

extern u8 *func_020bbe04(void);
extern void NNS_G3dGeBufferOP_N(s32 op, void *param, s32 count);
extern void NNS_G3dGlbFlushVP(void);

extern const s16 data_020f88c4[];
extern const u32 data_020f8760[];
extern const u32 data_020f8780[];

/* Returns the TEXIMAGE_PARAM color-0 transparency bit: 0 for A3I5/A5I3
 * alpha-indexed formats, 1 for all other formats. */
static inline u32 tex_color0(const Sprite *s) {
    switch (s->texFmt) {
        case TEXFMT_A3I5:
        case TEXFMT_A5I3:
            return 0;
        default:
            return 1;
    }
}

static inline void vec_copy(const Vec3 *s, Vec3 *d) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void ge_cmd1(s32 op, u32 v) {
    u32 data = v;
    NNS_G3dGeBufferOP_N(op, &data, 1);
}

static inline void ge_teximage_raw(u32 v) {
    ge_cmd1(GE_OP_TEXIMAGE_PARAM, v);
}

static inline void ge_polyattr(s32 light, s32 mode, s32 cull, s32 id, s32 alpha, s32 misc) {
    ge_cmd1(GE_OP_POLYGON_ATTR,
            (u32) light | ((u32) mode << 4) | ((u32) cull << 6) | (u32) misc | ((u32) id << 24) | ((u32) alpha << 16));
}

static inline void ge_vec(s32 op, s32 x, s32 y, s32 z) {
    u32 data[3];
    data[0] = x;
    data[1] = y;
    data[2] = z;
    NNS_G3dGeBufferOP_N(op, data, 3);
}

/* Packs two Q20.12 texel coordinates into a TEXCOORD word (s16 1/16-texel units). */
static inline void ge_texcoord(s32 s, s32 t) {
    ge_cmd1(GE_OP_TEXCOORD, (u16) (s16) (s >> 8) | ((u32) (u16) (s16) (t >> 8) << 16));
}

static inline void ge_cmd2(s32 op, u32 a, u32 b) {
    u32 data[2];
    data[0] = a;
    data[1] = b;
    NNS_G3dGeBufferOP_N(op, data, 2);
}

static inline void ge_vtx(s16 x, s16 y, s16 z) {
    ge_cmd2(GE_OP_VTX_16, (u16) x | ((u32) (u16) y << 16), (u16) z);
}

static inline void ge_begin(s32 type) {
    ge_cmd1(GE_OP_BEGIN_VTXS, type);
}

static inline void ge_popmtx(s32 n) {
    ge_cmd1(GE_OP_MTX_POP, n);
}

/* Mixed s32/int addition helper preserving commutative add operand order in X-rotations. */
static inline s32 fx_add(s32 a, int b) {
    return a + b;
}

/*
 * Renders the sprite quad queue in ctx for the camera orientation in cam.
 *
 * Returns immediately if the global entity list returned by func_020bbe04()
 * has a zero count at +0x2698. Otherwise:
 * 1. Copies each sprite's corner pair (a, b) into ctx->corners[sp->slot],
 *    billboard-rotating both vectors in Q20.12 fixed point by cam->angX (around X)
 *    then cam->angY (around Y) via the sin/cos table data_020f88c4 when sp->rotate
 *    is non-zero.
 * 2. Flushes the G3D view/projection state, resets the texture matrix to identity,
 *    switches to position-vector matrix mode, and sets full-bright material colors.
 * 3. Walks ctx's sorted draw entries and emits one textured quad per entry using
 *    NNS_G3dGeBufferOP_N: texture image/palette parameters (size lookup tables
 *    data_020f8780 for S and data_020f8760 for T), polygon attributes, optional
 *    model 4x4 matrix load (MODEL_FLAG_MATRIX), translation with optional model
 *    offset (MODEL_FLAG_OFFSET), object scale, and the 4 quad vertices
 *    (a, -b, -a, b) with either full-sprite or per-object UV bounds.
 */
void func_020c1598(Ctx *ctx, Cam *cam) {
    Sprite *sp;
    Entry *e;

    if (*(s32 *) (func_020bbe04() + ENTLIST_COUNT_OFF) == 0) {
        return;
    }

    /* Prepare each sprite's corner vectors in ctx->corners[sp->slot]. */
    for (sp = ctx->useSprites ? ctx->sprites : ctx->spriteEnd; sp != ctx->spriteEnd; sp = sp->next) {
        Corners *c = &ctx->corners[sp->slot];
        vec_copy(&sp->a, &c->a);
        vec_copy(&sp->b, &c->b);
        if (sp->rotate) {
            /* Rotate corner a around X by cam->angX. */
            {
                s32 idx, sn, cs, u, z, n;
                int t;
                idx    = (cam->angX >> 4) * 2;
                sn     = data_020f88c4[idx];
                cs     = data_020f88c4[idx + 1];
                u      = c->a.y;
                z      = c->a.z;
                t      = (s32) ((FX_HALF + (s64) z * sn) >> FX_SHIFT);
                n      = (s32) (((s64) u * cs + FX_HALF) >> FX_SHIFT) - t;
                c->a.y = n;
                t      = (s32) ((FX_HALF + (s64) u * sn) >> FX_SHIFT);
                t      = fx_add((s32) ((FX_HALF + (s64) z * cs) >> FX_SHIFT), t);
                c->a.z = t;
            }

            /* Rotate corner b around X by cam->angX. */
            {
                s32 idx, sn, cs, u, z, n;
                int t;
                idx    = (cam->angX >> 4) * 2;
                sn     = data_020f88c4[idx];
                cs     = data_020f88c4[idx + 1];
                u      = c->b.y;
                z      = c->b.z;
                t      = (s32) ((FX_HALF + (s64) z * sn) >> FX_SHIFT);
                n      = (s32) (((s64) u * cs + FX_HALF) >> FX_SHIFT) - t;
                c->b.y = n;
                t      = (s32) ((FX_HALF + (s64) u * sn) >> FX_SHIFT);
                t      = fx_add((s32) ((FX_HALF + (s64) z * cs) >> FX_SHIFT), t);
                c->b.z = t;
            }

            /* Rotate corner a around Y by cam->angY. */
            {
                s32 idx, cs, u, z, t, n;
                s64 sn;
                idx = cam->angY >> 4;
                sn  = data_020f88c4[idx * 2];
                cs  = data_020f88c4[idx * 2 + 1];
                u   = c->a.x;
                z   = c->a.z;
                t   = (s32) ((FX_HALF + (s64) z * sn) >> FX_SHIFT);
                n   = (s32) (((s64) u * cs + FX_HALF) >> FX_SHIFT);
                n += t;
                c->a.x = n;
                t      = (s32) ((FX_HALF + (s64) u * sn) >> FX_SHIFT);
                t      = (s32) ((FX_HALF + (s64) z * cs) >> FX_SHIFT) - t;
                c->a.z = t;
            }

            /* Rotate corner b around Y by cam->angY. */
            {
                s32 idx, sn, cs, u, z, t, n;
                idx = (cam->angY >> 4) * 2;
                sn  = data_020f88c4[idx];
                cs  = data_020f88c4[idx + 1];
                u   = c->b.x;
                z   = c->b.z;
                t   = (s32) ((FX_HALF + (s64) z * sn) >> FX_SHIFT);
                n   = (s32) (((s64) u * cs + FX_HALF) >> FX_SHIFT);
                n += t;
                c->b.x = n;
                t      = (s32) ((FX_HALF + (s64) u * sn) >> FX_SHIFT);
                t      = (s32) ((FX_HALF + (s64) z * cs) >> FX_SHIFT) - t;
                c->b.z = t;
            }
        }
    }

    NNS_G3dGlbFlushVP();
    ge_cmd1(GE_OP_MTX_MODE, MTX_MODE_TEXTURE);
    NNS_G3dGeBufferOP_N(GE_OP_MTX_IDENTITY, 0, 0);
    ge_cmd1(GE_OP_MTX_MODE, MTX_MODE_POSVEC);
    ge_cmd1(GE_OP_DIF_AMB, 0x7fffffff);
    ge_cmd1(GE_OP_SPE_EMI, 0x7fff);

    /* Emit geometry commands for each queued draw entry. */
    for (e = ctx->useEntries ? ctx->entries : ctx->entryEnd; e != ctx->entryEnd; e = e->next) {
        Obj *obj    = e->obj;
        Sprite *spr = obj->sprite;
        Corners *c  = &ctx->corners[spr->slot];
        s16 ax = c->a.x, ay = c->a.y, az = c->a.z;
        s16 bx = c->b.x, by = c->b.y, bz = c->b.z;
        u32 c0;
        Model *mdl;

        c0 = tex_color0(spr);
        {
            u32 t, s, f;
            t = spr->sizeT;
            t = data_020f8760[t];
            s = spr->sizeS;
            s = data_020f8780[s];
            f = spr->texFmt;
            f = (spr->texAddr >> 3) | (f << 26);
            f |= TEXGEN_TEXCOORD;
            f |= (s << 20);
            f |= (t << 23);
            f |= (c0 << 29);
            ge_teximage_raw(f);
        }
        if (spr->hasPltt) {
            /* 4-color palettes (TEXFMT_PLTT4) are 8-byte aligned (>> 3); others are 16-byte (>> 4). */
            ge_cmd1(GE_OP_PLTT_BASE, spr->plttAddr >> (4 - (spr->texFmt == TEXFMT_PLTT4)));
        }
        ge_polyattr(e->attr, 0, GX_CULL_NONE, e->id, e->alpha, 0);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_PUSH, 0, 0);
        mdl = obj->model;
        if (mdl->flags & MODEL_FLAG_MATRIX) {
            NNS_G3dGeBufferOP_N(GE_OP_MTX_LOAD_4x4, mdl->mtx, 16);
        }
        mdl = obj->model;
        if (mdl->flags & MODEL_FLAG_OFFSET) {
            s32 oz = mdl->offset.z, pz = obj->pos.z, oy = mdl->offset.y, py = obj->pos.y, ox = mdl->offset.x, px = obj->pos.x;
            ge_vec(GE_OP_MTX_TRANS, px + ox, py + oy, pz + oz);
        } else {
            ge_vec(GE_OP_MTX_TRANS, obj->pos.x, obj->pos.y, obj->pos.z);
        }
        ge_vec(GE_OP_MTX_SCALE, obj->scale.x, obj->scale.y, obj->scale.z);
        ge_begin(GX_BEGIN_QUADS);
        if (obj->model->customUv == 0) {
            ge_texcoord(spr->width, spr->height);
            ge_vtx(ax, ay, az);
            ge_texcoord(0, spr->height);
            ge_vtx(-bx, -by, -bz);
            ge_texcoord(0, 0);
            ge_vtx(-ax, -ay, -az);
            ge_texcoord(spr->width, 0);
            ge_vtx(bx, by, bz);
        } else {
            ge_texcoord(obj->s1, obj->t1);
            ge_vtx(ax, ay, az);
            ge_texcoord(obj->s0, obj->t1);
            ge_vtx(-bx, -by, -bz);
            ge_texcoord(obj->s0, obj->t0);
            ge_vtx(-ax, -ay, -az);
            ge_texcoord(obj->s1, obj->t0);
            ge_vtx(bx, by, bz);
        }
        NNS_G3dGeBufferOP_N(GE_OP_END_VTXS, 0, 0);
        ge_popmtx(1);
    }
}
