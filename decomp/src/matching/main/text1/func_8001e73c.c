typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 x;
    u16 y;
    u8 ch;
    u8 pad5;
} DbgChar;

extern u16 D_8011db2a;
extern u16 D_8011db2c;
extern s16 g_dbg_font_char_count;
extern u8 g_dbg_font_ready;
extern DbgChar g_dbg_font_chars[0x800];

static __inline__ void put_dbg_char(u16 x, u16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        DbgChar *c = &g_dbg_font_chars[g_dbg_font_char_count];
        c->ch = ch;
        c->x = x;
        c->y = y;
        g_dbg_font_char_count++;
    }
}

void func_8001e73c(u8 *s) {
    while (*s != 0) {
        switch (*s) {
        case '\n':
            D_8011db2c += 8;
            D_8011db2a = 0x28;
            break;
        case '\t':
            D_8011db2a = (((D_8011db2a >> 3) & 0x1FF8) + 8) << 3;
            break;
        case ' ':
            D_8011db2a += 8;
            break;
        default:
            put_dbg_char(D_8011db2a, D_8011db2c, *s);
            D_8011db2a += 8;
            break;
        }
        s++;
    }
    D_8011db2c += 8;
    D_8011db2a = 0x28;
}
