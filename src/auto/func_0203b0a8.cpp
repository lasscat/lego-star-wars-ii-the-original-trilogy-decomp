#include "m2c.h"

// Fixed-point 20.12 and allocation / state constants observed in this routine.
enum {
    FX_ONE           = 0x1000,
    ACTOR_SIZE       = 0x1c0,
    ACTOR_HEAP       = 3,
    ACTOR_ALIGN      = 4,
    ACTOR_TYPE_FLAGS = 8,
    ACTOR_MODEL_IDX  = 6,
    ACTOR_SCALE      = 1,
    FLAG_BIT24       = 0x1000000,
    ACTION_ID_19     = 0x19,
    ACTION_ID_0      = 0,
    INTERACT_ARG     = 4,
    TIMER_INIT       = 30,
    STATE_INIT       = 0,
    STATE_ACTIVE     = 1,
    STATE_WAIT       = 2,
    STATE_IDLE       = 3,
    STATE_CLEANUP    = 4
};

struct V3 {
    s32 x, y, z;
};

struct R3 {
    u16 x, y, z;
};

// 0x48-byte transform record populated by func_020accac (pos at +0x24,
// scale at +0x30, rotation at +0x3c, dirty flags at +0x44..+0x45).
struct Mtx {
    s32 d[0x12];
};

struct Flags14E {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;
};

// Declaration-only partial interfaces: unknown virtuals retain observed vtable slots.
class Target {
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
};

class Entity {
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
    virtual void action(int, int, int, int); // Slot 0x24.
    virtual void unknown28();
    virtual void interact(void *, int, int); // Slot 0x2c.

    u8 pad04[0x40 - 0x04];
    u8 field_40;           // +0x40
    u8 pad41[0x64 - 0x41];
    s32 field_64;          // +0x64: vertical velocity / rate updated via func_02007f24
    u8 pad68[0xb0 - 0x68];
    V3 pos;                // +0xb0
    u8 padbc[0xca - 0xbc];
    u16 field_ca;          // +0xca: yaw angle passed to func_020accac rotation y
    u8 padcc[0x14e - 0xcc];
    Flags14E field_14e;    // +0x14e: bit 1 gates transition from STATE_WAIT to STATE_CLEANUP
    u8 pad150[0x194 - 0x150];
    s32 field_194;         // +0x194: flags word (bit 24 tested in STATE_INIT, restored in STATE_CLEANUP)
    u8 pad198[0x1ad - 0x198];
    u8 field_1ad;          // +0x1ad
    u8 pad1ae[0x6ba - 0x1ae];
    u8 field_6ba;          // +0x6ba
    u8 field_6bb;          // +0x6bb: index into data_020ef590 (0x18-byte entries)
};

// Spawned 0x1c0-byte actor constructed by func_0200af90.
struct Actor {
    u8 pad00[0xb0];
    V3 pos;                // +0xb0
    u8 padbc[0xd1 - 0xbc];
    u8 dirty;              // +0xd1: set when pos changes
};

// State-controller object dispatched from vtable data_020fe168.
struct Self {
    void *vtbl;            // +0x00
    Entity *entity;        // +0x04
    u8 pad08[0x0c - 0x08];
    u8 field_c;            // +0x0c: bit 0 set on completion / abort
    u8 field_d;            // +0x0d: state index (0..4)
    u8 pad0e[0x10 - 0x0e];
    Target *target;        // +0x10
    s32 timer;             // +0x14: countdown in STATE_ACTIVE (starts at 30)
    u8 pad18[0x20 - 0x18];
    s32 start_y;           // +0x20: entity->pos.y captured on STATE_INIT
    u8 pad24[0x30 - 0x24];
    Actor *actor;          // +0x30: spawned actor synced to entity->pos in STATE_ACTIVE
};

struct Data020EF590Entry {
    s32 x;
    u8 pad[0x14];
};

extern "C" {
void func_0203b4f0(void *);
void func_0203b574(void *, s32);
void func_02007f24(s32 *, f64);
void *func_0205e80c(s32, s32, s32);
void func_020accac(Mtx *, const V3 *, const R3 *, const V3 *);
Actor *func_0200af90(Actor *, s32, s32, s32, s32, const Mtx *);
void func_02018200(void *, void *, s32);
extern const Data020EF590Entry data_020ef590[];
}

static inline s32 fx_from_double(f64 value) {
    s32 r;
    func_02007f24(&r, value);
    return r;
}

static inline s32 v3_ne(const V3 *a, const V3 *b) {
    s32 r;
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline void v3_set(V3 *d, const V3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void actor_set_pos(Actor *a, const V3 *v) {
    if (v3_ne(&a->pos, v)) {
        v3_set(&a->pos, v);
        a->dirty = 1;
    }
}

static inline void v3_init(V3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void r3_init_zero_y(R3 *r, Entity *e) {
    r->x = 0;
    r->y = e->field_ca;
    r->z = 0;
}

// Per-frame state update (dispatched via data_020fe168). First runs the shared
// abort check func_0203b4f0, then steps self->field_d through states 0..4:
// - STATE_INIT (0): requires entity->field_194 bit 24 and non-null target (else
//   sets self->field_c bit 0). Sets flags, triggers entity->action(0x19, 1, 1, 0),
//   allocates/constructs the 0x1c0-byte actor at entity pos/yaw with unit scale
//   via func_0205e80c/func_020accac/func_0200af90, faces/links entity to target
//   (func_02018200), initializes timer=30, start_y, field_64=0.4, field_40=0,
//   and advances to STATE_ACTIVE.
// - STATE_ACTIVE (1): decrements timer. On expiry, zeroes field_64/field_194,
//   switches to STATE_WAIT, calls func_0203b574(self, 0), entity->action(0x19,0,1,0),
//   and entity->interact(target, target->unknown44(), 4). While running, sets
//   field_64 to 0.115 once entity->pos.y - start_y >= 6.0 else 0.4, and toggles
//   func_0203b574 with (timer % 2 == 0). Syncs self->actor->pos to entity->pos.
// - STATE_WAIT (2): waits until entity->field_14e.b1 == 1, then calls
//   func_0203b574(self, 0), entity->action(0, 0, 1, 0), sets field_40=1, and
//   moves to STATE_CLEANUP.
// - STATE_CLEANUP (4): sets field_40=1, restores entity->field_194 from
//   data_020ef590[entity->field_6bb].x, clears field_6ba/field_1ad, and marks
//   self->field_c bit 0.
extern "C" void func_0203b0a8(Self *self) {
    func_0203b4f0(self);
    switch (self->field_d) {
        case STATE_INIT:
            if ((self->entity->field_194 & FLAG_BIT24) != 0 && self->target != (void *) 0) {
                Actor *a;
                self->entity->field_1ad = 1;
                self->entity->field_6ba = 1;
                self->entity->action(ACTION_ID_19, 1, 1, 0);
                {
                    s32 ok = 0; // FAKE: models mwcc C++ empty-dtor conditional-temp guard flag (~Mtx() {}) without emitting a
                                // weak COMDAT _ZN...D1Ev section
                    a = (Actor *) func_0205e80c(ACTOR_SIZE, ACTOR_HEAP, ACTOR_ALIGN);
                    if (a != (void *) 0) {
                        Mtx mtx;
                        V3 scale;
                        R3 rot;
                        v3_init(&scale, FX_ONE, FX_ONE, FX_ONE);
                        r3_init_zero_y(&rot, self->entity);
                        func_020accac(&mtx, &self->entity->pos, &rot, &scale);
                        ok = 1; // FAKE: guard set after Mtx ctor triggers local CSE with scale=1 before func_0200af90
                        a  = func_0200af90(a, ACTOR_TYPE_FLAGS, ACTOR_MODEL_IDX, ACTOR_SCALE, 0, &mtx);
                    }
                    if (ok) { // FAKE: folded away in backend after local CSE (models empty ~Mtx() {} conditional cleanup)
                        a = (Actor *) ((s32) a + 0);
                    }
                }
                self->actor = a;
                func_02018200(self->entity, self->target, 0);
                self->timer            = TIMER_INIT;
                self->field_d          = STATE_ACTIVE;
                self->start_y          = self->entity->pos.y;
                self->entity->field_64 = fx_from_double(0.4);
                self->entity->field_40 = 0;
            } else {
                self->field_c |= 1;
            }
            break;
        case STATE_ACTIVE:
            if (self->timer-- == 0) {
                s32 r;
                self->entity->field_64 = 0;
                self->field_d          = STATE_WAIT;
                func_0203b574(self, 0);
                self->entity->action(ACTION_ID_19, 0, 1, 0);
                self->entity->field_194 = 0;
                r                       = self->target->unknown44();
                self->entity->interact(self->target, r, INTERACT_ARG);
            } else {
                if (self->entity->pos.y - self->start_y >= fx_from_double(6.0)) {
                    self->entity->field_64 = fx_from_double(0.115);
                } else {
                    self->entity->field_64 = fx_from_double(0.4);
                }
                if ((self->timer % 2) == 0) {
                    func_0203b574(self, 1);
                } else {
                    func_0203b574(self, 0);
                }
            }
            actor_set_pos(self->actor, &self->entity->pos);
            break;
        case STATE_WAIT:
            if (self->entity->field_14e.b1 != 1) {
                return;
            }
            func_0203b574(self, 0);
            self->entity->action(ACTION_ID_0, 0, 1, 0);
            self->field_d          = STATE_CLEANUP;
            self->entity->field_40 = 1;
            break;
        case STATE_IDLE:
            break;
        case STATE_CLEANUP:
            self->entity->field_40  = 1;
            self->entity->field_194 = data_020ef590[self->entity->field_6bb].x;
            self->entity->field_6ba = 0;
            self->entity->field_1ad = 0;
            self->field_c |= 1;
            break;
    }
}
