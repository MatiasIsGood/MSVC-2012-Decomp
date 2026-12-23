// @ 0x10144250 open 40% partial: only the leaf-kind tests (1 << kind & 6, the t->field_24 definition walk with range overlap, the tls_123f4/tls_dcdc/tls_850->field_398 gate, the kind switch with the field_3b storage-class tests and tls_11698/tls_dd08 checks) are approximated; the original's 658 bytes have more range/alias tests and cold blocks at 0x102b91f5/0x102b9219/0x102b922a/0x102b923f
struct tagSYM;
class Tuple {
public:
    void *vtable;          // 0x00
    Tuple *next;           // 0x04
    unsigned opcode;       // 0x08
    unsigned char kind;    // 0x0c
    unsigned char flags;   // 0x0d
    char field_e[2];
    unsigned type;         // 0x10
    int field_14;          // 0x14
    Tuple *prev;           // 0x18
    void *block;           // 0x1c
    char field_20[4];
    void *field_24;        // 0x24
    char field_28[8];
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;    // 0x08
    char field_9[3];
    int field_c;           // 0x0c
    char field_10[4];
    int field_14;          // 0x14
    Tuple *field_18;       // 0x18
    char field_1c[8];
    int field_24;          // 0x24
    int field_28;          // 0x28
    char field_2c[0xf];
    unsigned char field_3b; // 0x3b
};
struct tagMOD {
    char field_0[0x398];
    unsigned field_398;    // 0x398
};
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcdc;
extern __declspec(thread) int tls_11698;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) tagMOD *tls_850;

// Whether a leaf operand may change: a memory operand whose definition is a
// live, unaliased value of known size, or a register whose range overlaps.
int __fastcall SzoLeafChangeable(Tuple *t, int offset)
{
    unsigned char kind = t->kind;
    Tuple *x;
    if (kind == 1) {
        if ((1 << kind) & 6) {
            tagSYM *sym = (tagSYM *)t->field_24;
            if (sym->field_18 && offset < (int)(t->type & 0xfff)) {
                for (x = (Tuple *)sym->field_18->dst; x; x = x->next) {
                    unsigned char k = x->kind;
                    if (!((1 << k) & 6))
                        continue;
                    tagSYM *xs = (tagSYM *)x->field_24;
                    if (xs->field_c != sym->field_c)
                        continue;
                    if (xs != sym && xs->field_28 >= offset)
                        break;
                    if (xs->field_28 + xs->field_24 <= offset)
                        break;
                }
            }
        }
        if (tls_123f4 == 0 && tls_dcdc == 0 && !(tls_850->field_398 & 0x78000000)) {
            if (offset < (int)(t->type & 0xfff))
                return 0;
        }
        return 1;
    }
    switch (kind) {
    case 2:
        return offset < (int)(t->type & 0xfff) && !((unsigned)t->block & 0x100);
    case 5:
        if (offset >= 4) {
            if (tls_dd08 == 0)
                return 1;
        }
        return 1;
    default:
    {
        tagSYM *sym = (tagSYM *)t->field_24;
        if (sym && (unsigned)(sym->field_3b >> 5) & 0xf) {
            unsigned storage = (sym->field_3b >> 5) & 0xf;
            if (storage == 3 || storage == 2)
                return 1;
            if (tls_11698 >= offset && (sym->field_18, (offset - 1) & sym->field_14) == 0)
                return 1;
        }
        return 0;
    }
    }
    return 0;
}

