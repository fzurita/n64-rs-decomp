typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;

typedef struct {
    u8 data[0x68];
} OSPfs;

typedef struct {
    u32 gameCode;
    u32 eepromSize;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg;

typedef struct {
    u32 dataCrc;
    u32 hdrCrc;
    u8 hdr[0x10];
    u8 data[1];
} SaveBuf;

typedef struct {
    u32 crc0;
    u32 magic0;
    u32 tag0;
    u32 pat0;
    u32 crc1;
    u32 tag1;
    u32 verSlots;
    u32 pat1;
} EepromHdr;

extern void *memcpy(void *, void *, s32);
extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80007ff0(void *, s32, s32);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern s32 osEepromProbe(void *);
extern s32 osEepromLongRead(void *, u8, void *, s32);
extern s32 osEepromLongWrite(void *, u8, void *, s32);
extern u32 adler32(u32, void *, u32);
extern s32 func_800240c0(void *, void *, s32);

extern SaveCfg D_801042b0;
extern void *D_801042d0;
extern u8 *D_801042d4;
extern OSContStatus *D_801042d8;
extern u8 D_801042dc;
extern u8 D_801042dd;
extern s32 (*D_801042e0)(s32);
extern EepromHdr D_801042f0;
extern s32 D_80104310;
extern SaveBuf *D_80104314;
extern u32 D_80104318;
extern u8 D_8010431c;
extern u8 pad_motor_ramp_tick_all_channels_msgq[];
extern u8 D_80102388;
extern OSContStatus pad_type_entries[];

s32 func_80006a68(SaveCfg *cfg, s32 (*cb)(s32)) {
    EepromHdr hdr;
    s32 err;
    s32 res;

    D_801042e0 = cb;
    memcpy(&D_801042b0, cfg, 0x20);
    D_8010431c = 1;
    D_801042d0 = pad_motor_ramp_tick_all_channels_msgq;
    D_801042d4 = &D_80102388;
    D_801042d8 = pad_type_entries;
    D_80104318 = D_801042b0.dataSize + 0x18;
    D_80104314 = func_800020c0(D_801042b0.dataSize + 0x118, 0x81);
    D_80104310 = (D_801042b0.eepromSize != 0) ? 1 : 2;
    event_gate_idle_stop_thread();
    D_801042dc = (osEepromProbe(D_801042d0) != 0);
    event_gate_reset_start_thread();
    if (D_801042b0.eepromSize != 0) {
        if (D_801042dc == 0) {
            if (D_801042e0 != NULL) {
                D_801042e0(8);
            }
            return 0;
        }
        if (D_801042dc == 1) {
            hdr.magic0 = 0xF5F5F5F5;
            hdr.tag1 = 0x47414D45;
            hdr.tag0 = 0x47535953;
            hdr.pat0 = 0xAAAAAAAA;
            hdr.pat1 = 0x55555555;
            hdr.verSlots = (((u16 *)&D_801042b0)[5] << 16) | D_801042b0.numSlots;
            hdr.crc0 = adler32(adler32(0, NULL, 0), &hdr.magic0, 0xC);
            hdr.crc1 = adler32(adler32(0, NULL, 0), &hdr.tag1, 0xC);
        retry_read:
            event_gate_idle_stop_thread();
            err = osEepromLongRead(D_801042d0, 0, &D_801042f0, 0x20);
            event_gate_reset_start_thread();
            if (err != 0) {
                res = 0;
                if (D_801042e0 != NULL) {
                    res = D_801042e0(9);
                }
                if (res == 1) {
                    goto retry_read;
                }
                D_801042dc = 0;
                D_80104310 = 2;
                return 0;
            }
            if (func_800240c0(&hdr, &D_801042f0, 0x20) != 0) {
                res = 0;
                if (D_801042e0 != NULL) {
                    res = D_801042e0(8);
                }
                if (res == 1) {
                    goto retry_read;
                }
                if (res == 2) {
                    u8 *buf;
                    s32 i;
                    s32 (*fn)(s32);
                    if (D_801042b0.eepromSize < D_801042b0.numSlots * D_80104318 + 0x20) {
                        { u32 ee = D_801042b0.eepromSize; if ((ee << 1) & 1U) { if (ee & 2U) err = 1; else err = 2; } }
                        if (D_801042e0 != NULL) {
                            D_801042e0(2);
                        }
                        return 0;
                    }
                    do { buf = func_800020c0(D_801042b0.eepromSize, 8); } while (0);
                    func_80007ff0(buf, 0, D_801042b0.eepromSize);
                    for (i = 0; i < D_801042b0.numSlots; i++) {
                        SaveBuf *sb = (SaveBuf *)(buf + (i * (D_801042b0.dataSize + 0x18) + 0x20));
                        sb->hdrCrc = adler32(adler32(0, NULL, 0), sb->hdr, 0x10);
                        sb->dataCrc = adler32(adler32(0, NULL, 0), sb->data, D_801042b0.dataSize);
                    }
                retry_write:
                    event_gate_idle_stop_thread();
                    if (osEepromLongWrite(D_801042d0, 0, buf, D_801042b0.eepromSize) != 0) {
                        event_gate_reset_start_thread();
                        fn = D_801042e0;
                        if (fn != NULL) {
                            goto call_cb9;
                        }
                        res = 0;
                        goto check_cb9;
                    }
                    {
                        s32 err2 = osEepromLongWrite(D_801042d0, 0, &hdr, 0x20);
                        event_gate_reset_start_thread();
                        if (err2 != 0) {
                            res = 0;
                            fn = D_801042e0;
                            if (fn != NULL) {
                            call_cb9:
                                res = fn(9);
                            }
                        check_cb9:
                            if (res == 1) {
                                goto retry_write;
                            }
                            D_801042dc = 0;
                            D_80104310 = 2;
                            func_8000227c(buf);
                            return 0;
                        }
                    }
                    func_8000227c(buf);
                    goto retry_read;
                }
                return 0;
            }
        }
    }
    D_801042dd = 0;
    return 1;
}
