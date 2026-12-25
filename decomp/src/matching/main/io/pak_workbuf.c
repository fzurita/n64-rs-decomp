/* Merged Pure-C TU: main/io/pak_workbuf (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg_u2;
typedef struct {
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg_u3;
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
typedef struct {
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg_u7;
typedef struct {
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg_u8;
typedef struct {
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg_u9;

extern void *D_801042d0;
extern u8 *D_801042d4;
extern OSContStatus *D_801042d8;
extern OSPfs D_80104320[];
extern u8 D_801042dc;
extern u8 D_801042dd;
extern EepromHdr D_801042f0;
extern s32 D_80104310;
extern u32 D_80104318;
extern u8 D_8010431c;
extern u8 pad_motor_ramp_tick_all_channels_msgq[];
extern u8 D_80102388;
extern OSContStatus pad_type_entries[];

extern s32 osContStartQuery(void *);
extern void osContGetQuery(OSContStatus *);
extern s32 osPfsInitPak(void *, OSPfs *, s32);
extern s32 osPfsRepairId(OSPfs *);
extern s32 osRecvMesg(void *, void *, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u32 adler32(u32, void *, u32);
extern s32 osPfsReadWriteFile(OSPfs *, s32, u8, s32, s32, void *);
extern s32 osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, s32, s32 *);
extern s32 osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern void *memcpy(void *, void *, s32);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern void *heap_alloc(s32, s32);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern s32 osEepromProbe(void *);
extern s32 osEepromLongRead(void *, u8, void *, s32);
extern s32 osEepromLongWrite(void *, u8, void *, s32);
extern s32 func_800240c0(void *, void *, s32);

s32 pak_mempak_probe_init(s32 chan) {
    extern s32 (*D_801042e0)(s32);

    s32 err;
    s32 res;
retry:
    err = 0;
    if ((*D_801042d4 >> chan) & 1) {
        if ((D_801042d8[chan].type & 5) == 5) {
            switch (osPfsInitPak(D_801042d0, &D_80104320[chan], chan)) {
                case 1:
                    osContStartQuery(D_801042d0);
                    osRecvMesg(D_801042d0, NULL, 1);
                    osContGetQuery(D_801042d8);
                    if (D_801042d8[chan].errno == 8) {
                        goto no_cont;
                    }
                    err = 1;
                    break;
                case 2:
                    err = 7;
                    break;
                case 4:
                    err = 9;
                    break;
                case 10: {
                    res = 0;
                    if (D_801042e0 != NULL) {
                        res = D_801042e0(8);
                    }
                    switch (res) {
                        case 1:
                            goto retry;
                        case 2:
                            osPfsRepairId(&D_80104320[chan]);
                            goto retry;
                        case 0:
                            return 0;
                    }
                    break;
                }
                case 0:
                    return 0;
                case 11:
                    if (D_801042e0 != NULL) {
                        D_801042e0(13);
                    }
                    return 13;
            }
            {
                res = 0;
                if (D_801042e0 != NULL) {
                    res = D_801042e0(err);
                }
                switch (res) {
                    case 0:
                        return err;
                    case 1:
                    case 2:
                        goto retry;
                }
            }
        } else {
            if (D_801042e0 != NULL) {
                D_801042e0(12);
            }
            return 12;
        }
    } else {
no_cont:
        if (D_801042e0 != NULL) {
            D_801042e0(11);
        }
        return 11;
    }
    return err;
}

s32 pak_mempak_write(s32 chan, s32 slot, void *hdr, void *data, s32 size) {
    extern SaveCfg D_801042b0;
    extern s32 (*D_801042e0)(s32);
    extern SaveBuf *D_80104314;

    u8 extName[4];
    s32 fileNo;
    s32 initErr;
    s32 allocSize;
    s32 err;
    s32 res;

retry_init:
    initErr = pak_mempak_probe_init(chan);
    if (initErr != 0) {
        goto ret_init;
    }
    mem_fill_byte_fast(extName, 0, 4);
    if (slot != 0) {
        extName[0] = slot + 0x11;
    } else {
        extName[0] = 0;
    }
    allocSize = (size + 0x117) & ~0xFF;
retry_alloc:
    switch (osPfsAllocateFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, allocSize, &fileNo)) {
        case 0:
            err = 0;
            break;
        case 1:
            osContStartQuery(D_801042d0);
            osRecvMesg(D_801042d0, NULL, 1);
            osContGetQuery(D_801042d8);
            if (D_801042d8[chan].errno == 8) {
                if (D_801042e0 != NULL) {
                    D_801042e0(11);
                }
                return 11;
            }
            err = 1;
            break;
        case 2:
            err = 7;
            break;
        case 3:
        case 4:
        case 5:
            err = 9;
            break;
        case 7:
        case 8:
            err = 2;
            break;
        case 9:
            err = 6;
            break;
    }
    if (err != 0) {
        res = 0;
        if (D_801042e0 != NULL) {
            res = D_801042e0(err);
        }
        switch (err) {
            case 1:
            case 9:
                if (res != 0) {
                    goto retry_alloc;
                }
                goto ret_err;
            case 6:
                if (res != 0) {
                    if (osPfsDeleteFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName) != 0) {
                        err = 5;
                        if (D_801042e0 != NULL) {
                            D_801042e0(err);
                        }
                        goto ret_err;
                    }
                    goto retry_alloc;
                }
                goto ret_err;
            case 2:
                goto ret_err;
            case 7:
                goto check_retry_init;
            default:
                goto ret_err;
        }
    } else {
        SaveBuf *buf = D_80104314;
        mem_fill_byte_fast(buf, 0, allocSize);
        memcpy(buf->data, data, size);
        memcpy(buf->hdr, hdr, 0x10);
        buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
        buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize);
        if (osPfsReadWriteFile(&D_80104320[chan], fileNo, 1, 0, allocSize, D_80104314) != 0) {
            err = 5;
            if (D_801042e0 != NULL) {
                res = D_801042e0(err);
            } else {
                res = 0;
            }
        check_retry_init:
            if (res != 0) {
                goto retry_init;
            }
        ret_err:
            return err;
        }
        goto ret_init;
    }
ret_init:
    return initErr;
}

s32 pak_mempak_read(s32 chan, s32 slot, void *dst, s32 size) {
    extern SaveCfg_u2 D_801042b0;
    extern s32 (*D_801042e0)(s32);
    extern SaveBuf *D_80104314;

    u8 extName[4];
    s32 fileNo;
    s32 readSize;
    s32 initErr;
    s32 findErr;
    s32 res;

retry:
    initErr = pak_mempak_probe_init(chan);
    if (initErr != 0) {
        goto ret_init;
    }
    mem_fill_byte_fast(extName, 0, 4);
    if (slot != 0) {
        extName[0] = slot + 0x11;
    } else {
        extName[0] = 0;
    }
    readSize = (size + 0x117) & ~0xFF;
    switch (osPfsFindFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, &fileNo)) {
        case 0:
            findErr = 0;
            break;
        case 1:
            findErr = 1;
            osContStartQuery(D_801042d0);
            osRecvMesg(D_801042d0, NULL, 1);
            osContGetQuery(D_801042d8);
            if (D_801042d8[chan].errno == 8) {
                findErr = 11;
            }
            break;
        case 2:
            findErr = 7;
            break;
        case 3:
        case 4:
            findErr = 9;
            break;
        case 5:
            findErr = 3;
            break;
    }
    if (findErr != 0) {
        return findErr;
    }
    if (osPfsReadWriteFile(&D_80104320[chan], fileNo, 0, 0, readSize, D_80104314) != 0) {
        findErr = 4;
        if (D_801042e0 != NULL) {
            res = D_801042e0(4);
        } else {
            res = 0;
        }
        if (res != 0) {
            goto retry;
        }
        return findErr;
    }
    {
        SaveBuf *buf = D_80104314;
        if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
            if (buf->dataCrc == adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize)) {
                memcpy(dst, buf->data, size);
                goto ret_init;
            }
        }
        return 4;
    }
ret_init:
    return initErr;
}

void pak_mempak_read_headers(s32 chan, u8 *dst) {
    extern SaveCfg_u3 D_801042b0;
    extern SaveBuf *D_80104314;

    u8 extName[4];
    s32 fileNo;
    s32 i;
    SaveBuf *buf;

    for (i = 0; i < D_801042b0.numSlots; i++) {
        if (pak_mempak_probe_init(chan) == 0) {
            mem_fill_byte_fast(extName, 0, 4);
            if (i != 0) {
                extName[0] = i + 0x11;
            } else {
                extName[0] = 0;
            }
            if (osPfsFindFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, &fileNo) == 0 &&
                osPfsReadWriteFile(&D_80104320[chan], fileNo, 0, 0, 0x20, D_80104314) == 0) {
                buf = D_80104314;
                if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    memcpy(dst + i * 0x10, buf->hdr, 0x10);
                } else {
                    mem_fill_byte_fast(dst + i * 0x10, 0, 0x10);
                }
            } else {
                mem_fill_byte_fast(dst + i * 0x10, 0, 0x10);
            }
        }
    }
}

s32 pak_workbuf_eeprom_format_verify(SaveCfg *cfg, s32 (*cb)(s32)) {
    extern void heap_free(void *);
    extern SaveCfg D_801042b0;
    extern s32 (*D_801042e0)(s32);
    extern SaveBuf *D_80104314;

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
    D_80104314 = heap_alloc(D_801042b0.dataSize + 0x118, 0x81);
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
                    do { buf = heap_alloc(D_801042b0.eepromSize, 8); } while (0);
                    mem_fill_byte_fast(buf, 0, D_801042b0.eepromSize);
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
                            heap_free(buf);
                            return 0;
                        }
                    }
                    heap_free(buf);
                    goto retry_read;
                }
                return 0;
            }
        }
    }
    D_801042dd = 0;
    return 1;
}

s32 pak_workbuf_free(void) {
    extern s32 heap_free();
    extern s32 D_80104314;

    heap_free(D_80104314);
    return 1;
}

void set_engine_event_callback(s32 arg0) {
    extern s32 D_801042e0;

    D_801042e0 = arg0;
}

s32 pak_workbuf_write_gated_dispatch(s32 dev, u32 chan, s32 slot, void *hdr, void *data, s32 size) {
    extern SaveCfg_u7 D_801042b0;
    extern SaveBuf *D_80104314;

    s32 ret;
    if (dev == 0) {
        dev = D_80104310;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case 1: {
            SaveBuf *buf = D_80104314;
            mem_fill_byte_fast(buf, 0, D_80104318);
            memcpy(buf->data, data, size);
            memcpy(buf->hdr, hdr, 0x10);
            buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
            buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize);
            osEepromLongWrite(D_801042d0, (u8)((slot * D_80104318 + 0x20) >> 3), D_80104314, D_80104318);
            ret = 0;
            break;
        }
        case 2:
            if (chan >= 4) {
                return 10;
            }
            ret = pak_mempak_write(chan, slot, hdr, data, size);
            break;
    }
    event_gate_reset_start_thread();
    return ret;
}

s32 pak_workbuf_read_gated_dispatch(s32 dev, u32 chan, s32 slot, void *dst, s32 size) {
    extern SaveCfg_u8 D_801042b0;
    extern SaveBuf *D_80104314;

    s32 ret;
    if (dev == 0) {
        dev = D_80104310;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case 1: {
            SaveBuf *buf;
            osEepromLongRead(D_801042d0, (u8)((slot * D_80104318 + 0x20) >> 3), D_80104314, D_80104318);
            buf = D_80104314;
            if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                if (buf->dataCrc != adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize)) {
                    ret = 4;
                } else {
                    memcpy(dst, buf->data, size);
                    ret = 0;
                }
            } else {
                ret = 4;
            }
            break;
        }
        case 2:
            if (chan >= 4) {
                return 10;
            }
            ret = pak_mempak_read(chan, slot, dst, size);
            break;
    }
    event_gate_reset_start_thread();
    return ret;
}

void pak_workbuf_read_headers_gated_dispatch(s32 dev, s32 chan, u8 *dst) {
    extern SaveCfg_u9 D_801042b0;
    extern SaveBuf *D_80104314;

    if (dev == 0) {
        dev = D_80104310;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case 1: {
            s32 i;
            for (i = 0; i < D_801042b0.numSlots; i++) {
                SaveBuf *buf;
                u8 addr = (i * D_80104318 + 0x20) >> 3;
                osEepromLongRead(D_801042d0, addr, D_80104314, 0x18);
                buf = D_80104314;
                if (buf->hdrCrc != adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    mem_fill_byte_fast(dst, 0, 0x10);
                    dst += 0x10;
                } else {
                    memcpy(dst, buf->hdr, 0x10);
                    dst += 0x10;
                }
            }
            break;
        }
        case 2:
            pak_mempak_read_headers(chan, dst);
            break;
    }
    event_gate_reset_start_thread();
}
