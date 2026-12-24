typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL ((void *)0)

typedef struct {
    s32 handle;     /* 0x00 */
    u16 groupId;    /* 0x04 */
    u16 songId;     /* 0x06 */
    u8 vol;         /* 0x08 */
    u8 pad_9;       /* 0x09 */
    s16 active;     /* 0x0A */
    u8 flagC;       /* 0x0C */
    u8 flagD;       /* 0x0D */
    u8 resume;      /* 0x0E */
    u8 flagF;       /* 0x0F */
    u16 fadeOut;    /* 0x10 */
    u16 fadeIn;     /* 0x12 */
    u8 pad_14[0x10];/* 0x14..0x23 */
} SongInfo;

typedef struct {
    s32 key;        /* 0x00 */
    s32 handle;     /* 0x04 */
    u32 age;        /* 0x08 */
    u8 paused;      /* 0x0C */
    u8 pad[3];      /* 0x0D..0x0F */
} SongCache;

typedef struct {
    s32 oldHandle;  /* 0x00 (sp10) */
    u16 fadeOut;    /* 0x04 (sp14) */
    u16 pad_6;      /* 0x06 */
    s32 newHandle;  /* 0x08 (sp18) */
    u16 fadeIn;     /* 0x0C (sp1C) */
    u16 pad_E;      /* 0x0E */
    s32 data;       /* 0x10 (sp20) */
    u16 groupId;    /* 0x14 (sp24) */
    u16 songId;     /* 0x16 (sp26) */
    u8 vol;         /* 0x18 (sp28) */
    u8 pad_19[0xD]; /* 0x19..0x25 */
    s8 flags;       /* 0x26 (sp36) */
    u8 pad_27;      /* 0x27 */
} XFadeParams;

extern SongInfo ovl0_D_800fdcd0;
extern SongInfo ovl0_D_800fdd30;
extern u8 ovl0_D_800fde50;
extern u8 ovl0_D_800fde51;
extern u8 ovl0_D_800fde53;
extern SongCache ovl0_D_800fde60[8];
extern s8 ovl0_D_800fdee0;

extern s32 func_8005b468(u16);
extern void func_8007dc6c(s32);
extern void func_8007dcf4(s32);
extern void func_8007dd38(s32, s32, s32);
extern void func_8007e0f8(XFadeParams *, s32 *);
extern s32 func_800847e8(u16, u16, s32, s32);
extern void func_8008d91c(u8, s32, s32);
extern void ovl0_func_800dec10(u8);
extern u8 sndSeqGetValid(s32);
extern void sndSeqVolume(u8, u16, s32, s32);

#define FIND_CACHE(out, g, s, lbl) \
    { \
        s32 _i; \
        s32 _key = ((g) << 16) | (s); \
        for (_i = 0; _i < 8; _i++) { \
            if (ovl0_D_800fde60[_i].key == _key) { \
                (out) = &ovl0_D_800fde60[_i]; \
                goto lbl; \
            } \
        } \
        (out) = NULL; \
    lbl: ; \
    }

#define CLEAR_CACHE(e) \
    { \
        (e)->key = -1; \
        (e)->handle = 0; \
        (e)->age = 0; \
        ovl0_D_800fdee0--; \
    }

#define EVICT_OLDEST() \
    { \
        if (ovl0_D_800fdee0 == 8) { \
            s32 _oldest = 0; \
            s32 _i = 0; \
            u32 _maxAge = 0; \
            for (; _i < 8; _i++) { \
                if (ovl0_D_800fde60[_i].age > _maxAge) { \
                    _maxAge = ovl0_D_800fde60[_i].age; \
                    _oldest = _i; \
                } \
            } \
            func_8007dc6c(ovl0_D_800fde60[_oldest].handle); \
            ovl0_D_800fde60[_oldest].key = -1; \
        } \
    }

static __inline__ void clear_if_present(SongCache *e, s32 f) {
    if (f) {
        e = NULL;
    }
    if (e != NULL) {
        CLEAR_CACHE(e);
    }
}
void ovl0_func_800decc0(void) {
    s32 i;
    SongCache *e;

    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].key != -1) {
            ovl0_D_800fde60[i].age++;
        }
    }

    if (ovl0_D_800fde53 == 0) {
        if (ovl0_D_800fdd30.active == 0) {
            ovl0_D_800fdcd0 = ovl0_D_800fdd30;
            ovl0_D_800fdcd0.handle = -1;
            return;
        }
        FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found1);
        {
            if (e != NULL && sndSeqGetValid(e->handle)) {
                func_8007dcf4(e->handle);
                sndSeqVolume(ovl0_D_800fdd30.vol, ovl0_D_800fdd30.fadeIn, e->handle, 0);
                CLEAR_CACHE(e);
            } else {
                clear_if_present(e, 0);
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = func_800847e8(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, func_8005b468(ovl0_D_800fdd30.songId), 0);
            func_8008d91c(ovl0_D_800fdd30.vol, 0, 0xFD);
            }
        }
        ovl0_D_800fdcd0 = ovl0_D_800fdd30;
        ovl0_D_800fde53 = 1;
        return;
    }

    if (ovl0_D_800fdd30.active == 0) {
        ovl0_D_800fde50 = 1;
        ovl0_D_800fde51 = 1;
        ovl0_D_800fdd30.handle = -1;
        sndSeqVolume(0, ovl0_D_800fdd30.fadeOut, ovl0_D_800fdcd0.handle, 1);
        return;
    }

    if (sndSeqGetValid(ovl0_D_800fdcd0.handle)) {
        XFadeParams xf;
        s8 flags;

        if (ovl0_D_800fdd30.flagC == 0) {
            if (ovl0_D_800fdd30.flagD != 0) {
                flags = 0x40;
            } else {
                flags = 1;
            }
        } else {
            flags = 0;
        }
        if (ovl0_D_800fdd30.flagF == 1) {
            flags |= 4;
        }

        FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found2);
        if (ovl0_D_800fdd30.resume == 1) {
            if (e == NULL) {
                xf.data = func_8005b468(ovl0_D_800fdd30.songId);
                xf.groupId = ovl0_D_800fdd30.groupId;
                xf.songId = ovl0_D_800fdd30.songId;
                EVICT_OLDEST();
            } else if (sndSeqGetValid(e->handle)) {
                xf.newHandle = e->handle;
                flags |= 2;
                if (e->paused == 1) {
                    func_8007dd38(e->handle, -1, -1);
                }
                ovl0_D_800fdd30.handle = e->handle;
                CLEAR_CACHE(e);
            } else {
                CLEAR_CACHE(e);
                xf.data = func_8005b468(ovl0_D_800fdd30.songId);
                xf.groupId = ovl0_D_800fdd30.groupId;
                xf.songId = ovl0_D_800fdd30.songId;
                EVICT_OLDEST();
            }
        } else {
            if (e != NULL) {
                func_8007dc6c(e->handle);
                CLEAR_CACHE(e);
            }
            xf.data = func_8005b468(ovl0_D_800fdd30.songId);
            xf.groupId = ovl0_D_800fdd30.groupId;
            xf.songId = ovl0_D_800fdd30.songId;
            EVICT_OLDEST();
        }

        if (ovl0_D_800fdd30.flagC == 0) {
            EVICT_OLDEST();
            ovl0_func_800dec10(ovl0_D_800fdd30.flagD);
        }

        ovl0_D_800fde50 = 1;
        xf.flags = flags;
        xf.oldHandle = ovl0_D_800fdcd0.handle;
        xf.fadeOut = ovl0_D_800fdd30.fadeOut;
        xf.fadeIn = ovl0_D_800fdd30.fadeIn;
        xf.vol = ovl0_D_800fdd30.vol;
        ovl0_D_800fde51 = 0;
        func_8007e0f8(&xf, &ovl0_D_800fdd30.handle);
        return;
    }

    FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found3);
    if (ovl0_D_800fdd30.resume == 1) {
        if (e == NULL) {
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = func_800847e8(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, func_8005b468(ovl0_D_800fdd30.songId), 0);
            func_8008d91c(ovl0_D_800fdd30.vol, 0, 0xFD);
        } else if (sndSeqGetValid(e->handle)) {
            if (e->paused == 1) {
                func_8007dd38(e->handle, -1, -1);
            }
            func_8007dcf4(e->handle);
            sndSeqVolume(ovl0_D_800fdd30.vol, ovl0_D_800fdd30.fadeIn, e->handle, 0);
            ovl0_D_800fdd30.handle = e->handle;
            CLEAR_CACHE(e);
        } else {
            CLEAR_CACHE(e);
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = func_800847e8(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, func_8005b468(ovl0_D_800fdd30.songId), 0);
            func_8008d91c(ovl0_D_800fdd30.vol, 0, 0xFD);
        }
    } else {
        if (e != NULL) {
            if (sndSeqGetValid(e->handle)) {
                func_8007dc6c(e->handle);
            }
            CLEAR_CACHE(e);
        }
        EVICT_OLDEST();
        ovl0_D_800fdd30.handle = func_800847e8(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, func_8005b468(ovl0_D_800fdd30.songId), 0);
        func_8008d91c(ovl0_D_800fdd30.vol, 0, 0xFD);
    }

    ovl0_D_800fdcd0 = ovl0_D_800fdd30;
    ovl0_D_800fde50 = 0;
    ovl0_D_800fde51 = 0;
}
