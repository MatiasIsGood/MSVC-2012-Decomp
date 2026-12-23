// SymbolEmission::CompareSymOrderInternal: sort order of two symbols.
// Offsets of tagSYMBOL are the packed ones of emission.h.

struct tagMOD;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;                // 0x00
    char *name;                     // 0x04
    tagMOD *module;                 // 0x08
    tagSYMBOL *segment;              // 0x0c
    char field_10[16];              // 0x10
    unsigned flags;                 // 0x20
    unsigned field_24;              // 0x24
    unsigned long key;              // 0x28
    char field_2c[8];               // 0x2c
    unsigned char kind;             // 0x34
    unsigned char field_35;         // 0x35
    unsigned char flags_36;         // 0x36
    void *initializer;              // 0x37
    unsigned flags_3b;              // 0x3b
    char field_3f[12];              // 0x3f
    volatile unsigned char field_4b;// 0x4b
    unsigned char field_4c;         // 0x4c
    char field_4d[15];              // 0x4d
    unsigned char flags_5c;         // 0x5c
    unsigned char field_5d;         // 0x5d
    union {
        struct { tagSYMBOL *base; volatile unsigned char field_62; };
        struct { unsigned char field_5e; tagSYMBOL *associated; };
    };
    unsigned char field_63;         // 0x63
    unsigned emissionId;            // 0x64
    char field_68[24];              // 0x68
    tagSYMBOL *nextEntry;           // 0x80
    char field_84[9];               // 0x84
    unsigned char flags_8d;         // 0x8d
};
#pragma pack(pop)

extern __declspec(thread) unsigned tls_f70c;

class SymbolEmission {
    static int CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b);
};

static int CompareNames(tagSYMBOL *a, tagSYMBOL *b)
{
    char *s1 = a->name;
    char *s2 = b->name;
    for (;;) {
        char c = *s1;
        if (c != *s2)
            return (int)(unsigned char)c - (int)(unsigned char)*s2;
        if (c == 0)
            return 0;
        c = s1[1];
        if (c != s2[1])
            return (int)(unsigned char)c - (int)(unsigned char)s2[1];
        s1 += 2;
        s2 += 2;
        if (c == 0)
            return 0;
    }
}

// @ 0x1011c720 open 50% regalloc: the module/kind comparison cascade and the name compare are reconstructed; the association re-walk and the profile block order differ
int SymbolEmission::CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b)
{
    for (;;) {
        if (a->module != b->module)
            return a->module < b->module ? -1 : 1;

        unsigned ka = a->kind;
        if (ka == 9) {
            if (b->kind != 9)
                return 1;
        } else if (b->kind == 9) {
            return -1;
        } else if (ka == 4) {
            if (b->kind != 4)
                return 1;
            unsigned ea = a->emissionId;
            unsigned eb = b->emissionId;
            if (ea == 0)
                ea = ++tls_f70c;
            if (eb == 0)
                eb = ++tls_f70c;
            if (ea > eb)
                return -1;
            return 1;
        } else if (b->kind == 4) {
            return -1;
        } else if (ka == 3) {
            if (b->kind != 3)
                return 1;
            if (a->field_3f[11] == b->field_3f[11])
                return 1;
            a = (tagSYMBOL *)a->field_3f[11];
            b = (tagSYMBOL *)b->field_3f[11];
            continue;
        } else {
            unsigned kb = b->kind;
            if (kb == 3)
                return -1;
            tagSYMBOL *x = 0;
            tagSYMBOL *y = 0;
            if (ka == 1)
                x = (tagSYMBOL *)a->associated;
            else if (kb == 1)
                y = (tagSYMBOL *)b->associated;
            if (x == 0 && (a->field_4c == 0 || a->field_4c == 0x1b) &&
                a->field_4b == 7 && (a->field_62 == 5 || a->field_62 == 8))
                x = (tagSYMBOL *)a->field_5e;
            if (y == 0 && (b->field_4c == 0 || b->field_4c == 0x1b) &&
                b->field_4b == 7 && (b->field_62 == 5 || b->field_62 == 8))
                y = (tagSYMBOL *)b->field_5e;
            if (x != 0) {
                if (y == 0)
                    return 1;
                if (x == y) {
                    int r = CompareNames(a, b);
                    if (r != 0)
                        return r < 0 ? -1 : 1;
                    return (a->key < b->key) ? -1 : 1;
                }
                a = x;
                b = y;
                continue;
            }
            if (y != 0)
                return -1;
            {
                unsigned char f = (a->flags_36 >> 4) & 1;
                if (f != 0 && (b->flags_36 & 0x10) != 0)
                    return (a->key < b->key) ? -1 : 1;
                int r = CompareNames(a, b);
                return r < 0 ? -1 : 1;
            }
        }
    }
}

