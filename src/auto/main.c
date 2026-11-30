#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef s32 BOOL;
typedef void (*OSIrqFunction)(void);

/* One-halfword argument that func_02063a58 takes by value (passed through a stack temporary). */
typedef struct {
    s16 value;
} HalfArg;

/* Frame counters shared with the VBlank handler func_0205d1a0 (same layout as there): the main
 * loop bumps b once per iteration; every 60 VBlanks the handler copies b into a and clears it,
 * so a holds the number of loop iterations in the last 60 VBlanks. */
typedef struct {
    u8 a;         /* 0x00: iterations in the last 60-VBlank period */
    u8 b;         /* 0x01: iterations in the current period */
    u8 ticks;     /* 0x02: VBlanks in the current period */
    u8 pad[0x11]; /* 0x03 */
    u32 vblanks;  /* 0x14 */
} Counter;

extern void func_020628f4(void);
extern void TP_Init(void);
extern void func_020c96fc(void);
extern s32 GX_SetDefaultDMA(s32 arg0);
extern void GX_DispOff(void);
extern void RTC_Init(void);
extern void SND_Init(void);
extern void OS_SetIrqFunction(u32 intrBit, OSIrqFunction function);
extern s32 OS_EnableIrqMask(s32 arg0);
extern u32 OS_EnableInterrupts(void);
extern s32 func_020c987c(BOOL enable);
extern void MIi_CpuClear32(u32 data, void *dest, u32 size);
extern void func_0205aa8c(void);
extern BOOL func_0205e464(void);
extern void *func_0205e80c(s32 size, s32 arg1, s32 arg2);
extern void func_0205aff8(void *block);
extern void func_0206299c(void);
extern void func_0208580c(void *arg0);
extern void func_02065458(void);
extern void func_02066614(void);
extern void func_02054e08(void);
extern void func_02062e98(void);
extern void func_020abf98(void *arg0);
extern void GXx_SetMasterBrightness_(s16 *reg, s32 brightness);
extern void func_02063680(void);
extern void func_02064bd8(void);
extern void func_020540fc(void);
extern void func_0200f650(void);
extern void func_02055abc(void);
extern void func_02060c7c(void);
extern void func_020608b8(void);
extern void func_020ad320(void);
extern u32 func_020645bc(void *arg0);
extern void func_020b8d80(void);
extern void func_0205d158(void);
extern void func_020629c4(void);
extern void func_020bbac0(void);
extern void func_020c0f68(void);
extern void func_02063a58(s32 a0, s32 a1, HalfArg a2);
extern void func_02063a90(s32 a0, s32 a1);
extern void func_0205ecc4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_020013a4(void);
extern void func_02001480(void);
extern void VBlankIntr(void);

extern s32 data_027e02a8; /* flag word; bit 0x80 makes func_0205d1a0 skip the VRAM transfer */
extern s32 data_027e02a4; /* screen index used by func_0205d1a0 and func_02055a18 */
extern s32 data_027e02a0;
extern u32 data_027e02ac[4];
extern u8 data_02104d90[];
extern u8 data_027e0874[];
extern u8 data_021044a4[];
extern u8 data_02102900[];
extern Counter data_02102824;

/* ARM9 I/O registers and values written to them. */
enum {
    REG_POWCNT1           = 0x4000304, /* power control */
    REG_DISPCNT_SUB       = 0x4001000, /* engine B display control */
    REG_IME               = 0x4000208, /* interrupt master enable */
    REG_MASTER_BRIGHT     = 0x400006C, /* engine A master brightness */
    REG_MASTER_BRIGHT_SUB = 0x400106C, /* engine B master brightness */
    POWER_ENGINES         = 0x20E,     /* 2D engine A, 3D render, 3D geometry, 2D engine B */
    DISPCNT_MODE_GRAPHICS = 0x10000,   /* display mode bit 16; clearing it turns the display off */
    IRQ_VBLANK            = 0x1,
    IRQ_IPC_RECV_FIFO     = 0x40000,
    DEFAULT_DMA_CHANNEL   = 2,
    BRIGHTNESS_BLACK      = -16,       /* fully darkened (brightness-down mode, factor 16) */
    BLOCK_SIZE            = 0xC,       /* three words initialised by func_0205aff8 */
    SLOT_VALUE            = -0x1000,
};

static inline void power_on_engines(u32 power) {
    *(vu16 *) REG_POWCNT1 = (u16) ((*(vu16 *) REG_POWCNT1 & ~POWER_ENGINES) | power);
}

static inline void sub_display_off(void) {
    *(vu32 *) REG_DISPCNT_SUB &= ~DISPCNT_MODE_GRAPHICS;
}

static inline BOOL irq_master_enable(void) {
    u16 prev          = *(vu16 *) REG_IME;
    *(vu16 *) REG_IME = 1;
    return (BOOL) prev;
}

static inline void fill_words(void *dest, u32 data, u32 size) {
    MIi_CpuClear32(data, dest, size);
}

static inline void set_main_brightness(s32 brightness) {
    GXx_SetMasterBrightness_((s16 *) REG_MASTER_BRIGHT, brightness);
}

static inline void set_sub_brightness(s32 brightness) {
    GXx_SetMasterBrightness_((s16 *) REG_MASTER_BRIGHT_SUB, brightness);
}

/* Byte increment through an untyped pointer: the counter address reaches the pool as data_02102824+1. */
static inline void count_frame(void *counter) {
    (*(u8 *) counter)++;
}

/* ARM9 entry point. Powers up the 2D/3D engines, turns both displays off, initialises the
 * touch panel, RTC and sound, installs VBlankIntr and enables the VBlank and IPC receive
 * interrupts, then clears the frame state words and runs the subsystem initialisers with both
 * screens faded to black (func_0205d158 later replaces the VBlank handler with func_0205d1a0).
 * Never returns: each loop iteration runs func_020013a4 and func_02001480 and counts itself
 * in data_02102824.b. */
void main(void) {
    HalfArg value0;
    HalfArg value1;
    void *block;

    func_020628f4();
    TP_Init();
    func_020c96fc();
    GX_SetDefaultDMA(DEFAULT_DMA_CHANNEL);
    power_on_engines(POWER_ENGINES);
    GX_DispOff();
    sub_display_off();
    RTC_Init();
    SND_Init();
    OS_SetIrqFunction(IRQ_VBLANK, VBlankIntr);
    OS_EnableIrqMask(IRQ_VBLANK | IRQ_IPC_RECV_FIFO);
    irq_master_enable();
    OS_EnableInterrupts();
    func_020c987c(1);
    data_027e02a8 = 0;
    data_027e02a4 = 0;
    data_027e02a0 = 0;
    fill_words(data_027e02ac, 2, sizeof(data_027e02ac));
    func_0205aa8c();
    func_0205e464();
    /* func_0205aff8 sets the block to {0, 0, &block[1]} and stores it in data_021027f4. */
    block = func_0205e80c(BLOCK_SIZE, 3, 4);
    if (block != (void *) 0) {
        func_0205aff8(block);
    }
    func_0206299c();
    func_0208580c(data_02104d90);
    func_02065458();
    func_02066614();
    func_02054e08();
    func_02062e98();
    func_020abf98(data_027e0874);
    set_main_brightness(BRIGHTNESS_BLACK);
    set_sub_brightness(BRIGHTNESS_BLACK);
    func_02063680();
    func_02064bd8();
    func_020540fc();
    func_0200f650();
    func_02055abc();
    func_02060c7c();
    func_020608b8();
    func_020ad320();
    func_020645bc(data_021044a4);
    func_020b8d80();
    func_0205d158();
    func_020629c4();
    func_020bbac0();
    func_020c0f68();
    value0.value = SLOT_VALUE;
    func_02063a58(0, 0, value0);
    value1.value = SLOT_VALUE;
    func_02063a58(1, 0, value1);
    func_02063a90(0, 0);
    func_02063a90(1, 0);
    func_0205ecc4(data_02102900, 6, 0, 0, 0, 0);
    func_0205ecc4(data_02102900, 0xF, 1, 0, 0, 0);
    for (;;) {
        func_020013a4();
        func_02001480();
        count_frame(&data_02102824.b);
    }
}
