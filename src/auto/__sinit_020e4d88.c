#include "m2c.h"

/* 20.12 fixed-point XZ distance thresholds (func_02007eb4 / func_0202cca0). */
enum {
    DIST_10  = 10 << 12,  /* 0x0a000 */
    DIST_30  = 30 << 12,  /* 0x1e000 */
    DIST_60  = 60 << 12,  /* 0x3c000 */
    DIST_70  = 70 << 12,  /* 0x46000 */
    DIST_100 = 100 << 12, /* 0x64000 */
    DIST_150 = 150 << 12  /* 0x96000 */
};

typedef struct {
    s32 thr0;    /* 0x00: near distance band cutoff */
    s32 thr1;    /* 0x04: mid distance band cutoff */
    s32 thr2;    /* 0x08: far distance band cutoff */
    u8 pad0c[8]; /* 0x0c: kind/next metadata + choices pointer */
} DistanceRow;

typedef struct {
    u8 pad00[0x18];      /* 0x00: preceding .data entries (data_020fdc48..data_020fdc50) */
    DistanceRow rows[11]; /* 0x18: table at data_020fdc60 (20-byte stride, rows 0..10) */
} Data020fdc48;

extern Data020fdc48 data_020fdc48;

/*
 * Static initializer referenced from constructor table data_020fcbb0.
 * Populates the three 20.12 fixed-point XZ distance thresholds (thr0, thr1, thr2)
 * for each of the 11 entries in the table starting at data_020fdc60
 * (data_020fdc48 + 0x18), used by func_0202cca0, func_0202cbd4, func_0202cbf4,
 * and func_0202cc14.
 */
#pragma define_section INIT ".init"    \
                            ".init" RX
__declspec(INIT) void __sinit_020e4d88(void) {
    data_020fdc48.rows[0].thr0 = DIST_30;
    data_020fdc48.rows[0].thr1 = DIST_60;
    data_020fdc48.rows[0].thr2 = DIST_100;

    data_020fdc48.rows[1].thr0 = DIST_30;
    data_020fdc48.rows[1].thr1 = DIST_70;
    data_020fdc48.rows[1].thr2 = DIST_150;

    data_020fdc48.rows[2].thr0 = DIST_30;
    data_020fdc48.rows[2].thr1 = DIST_70;
    data_020fdc48.rows[2].thr2 = DIST_150;

    data_020fdc48.rows[3].thr0 = DIST_30;
    data_020fdc48.rows[3].thr1 = DIST_60;
    data_020fdc48.rows[3].thr2 = DIST_100;

    data_020fdc48.rows[4].thr0 = DIST_10;
    data_020fdc48.rows[4].thr1 = DIST_100;
    data_020fdc48.rows[4].thr2 = DIST_150;

    data_020fdc48.rows[5].thr0 = DIST_30;
    data_020fdc48.rows[5].thr1 = DIST_60;
    data_020fdc48.rows[5].thr2 = DIST_100;

    data_020fdc48.rows[6].thr0 = DIST_30;
    data_020fdc48.rows[6].thr1 = DIST_100;
    data_020fdc48.rows[6].thr2 = DIST_150;

    data_020fdc48.rows[7].thr0 = DIST_30;
    data_020fdc48.rows[7].thr1 = DIST_100;
    data_020fdc48.rows[7].thr2 = DIST_150;

    data_020fdc48.rows[8].thr0 = DIST_30;
    data_020fdc48.rows[8].thr1 = DIST_100;
    data_020fdc48.rows[8].thr2 = DIST_150;

    data_020fdc48.rows[9].thr0 = DIST_30;
    data_020fdc48.rows[9].thr1 = DIST_70;
    data_020fdc48.rows[9].thr2 = DIST_150;

    data_020fdc48.rows[10].thr0 = DIST_30;
    data_020fdc48.rows[10].thr1 = DIST_100;
    data_020fdc48.rows[10].thr2 = DIST_150;
}
