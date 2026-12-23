// @ 0x1012d020 open 81% regalloc: frame 0x28 vs 0x24 and registers differ; the shared `found` block and the /GS cookie path are shaped differently (no jump statement in our source)
// GoptFindCopyInitValue (globopt.obj): the initial value of a symbol at
// s->offset - s->base->offset when it is a never-written static (zero) or has a constant
// initializer: an int/float constant, or the address of the symbol it is initialized with.
// 2005: MSVC-2005-Decomp/c2/globopt.c:4507.
// build: /GS

#include <string.h>

struct tagFUNC;
struct tagSYM;
struct INITREC;

class TupleType {
public:
    unsigned bits;                                  // size 0..11, base type 12..16
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[2];
    TupleType type;                                 // 0x10
    char field_14[4];
    Tuple *prev;                                    // 0x18
    char field_1c[8];
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, __int64 value);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
};

struct tagSYM {
    unsigned ty;                                    // 0x00
    char field_4[4];
    unsigned char kind;                             // 0x08
    char field_9[2];
    unsigned char fl7;                              // 0x0b
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    char field_14[0x10];
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

struct tagSSR {
    char field_0[0x20];
    int flags;                                      // 0x20
    char field_24[0x10];
    unsigned char cls;                              // 0x34
    char field_35[2];
    void *init;                                     // 0x37
    char field_3b[4];
    unsigned char field_3f;                         // 0x3f
};

struct INITHDR {
    int f0;                                         // 0x00
    INITREC *list;                                  // 0x04
};

struct INITREC {
    int kind;                                       // 0x00
    INITREC *next;                                  // 0x04
    char data[0x16];                                // 0x08
};

static __forceinline int recField8(INITREC *r) { return *(int *)(r->data + 0); }        // key / valKind / skip
static __forceinline unsigned short recSize(INITREC *r) { return *(unsigned short *)(r->data + 4); }
static __forceinline int recOffset(INITREC *r) { return *(int *)(r->data + 4); }
static __forceinline unsigned char *recInl(INITREC *r) { return (unsigned char *)r->data + 6; }
static __forceinline int recAsize(INITREC *r) { return *(signed char *)(r->data + 8); }
static __forceinline int recCount(INITREC *r) { return *(int *)(r->data + 0x12); }

tagSSR *SsrInitSymLookup(tagFUNC *f, tagSSR *ssr, int key);
tagSYM *SSGetBESym(tagSSR *ssr);
tagSYM *SymMakeUserVar(tagSSR *sym);
tagSYM *SymMakeEquiv(tagSYM *a, unsigned long size, TupleType type, long offset);
void MscFloatConst(Tuple *c, int add);
extern unsigned *SymAddressOpcode;
extern __int64 Flzero;
extern const unsigned short g_10027cc0[];
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);

extern __declspec(thread) char tls_0[];

Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *f, tagSYM *s, TupleType ty, int readOnly)
{
    tagSSR *ssr = *(tagSSR **)((char *)s->base + 4);
    INITREC *r;
    int want, size, pos, isInt, found;
    int cls = (ty.bits >> 12) & 0x1f;
    Tuple *c;
    tagSYM *a;

    if (!ssr)
        return 0;
    if (ssr->cls == 1 && ((ssr->field_3f >> 1) & 7) == 6) {   // never-written static: zero
        if (cls == 5)
            return Tuple::MakeFloatConst(ty, Flzero);
        if ((1 << cls) & 0x1e)
            return Tuple::MakeIntConst(ty, 0);
        return 0;
    }
    if (!(ssr->flags & 0x480))
        return 0;
    isInt = (1 << cls) & 0x1e;
    if (!isInt && cls != 5)
        return 0;
    if (readOnly && !(s->fl7 & 0x80))
        return 0;
    INITHDR *init = (INITHDR *)ssr->init;
    if (!init || init->f0 != 0)
        return 0;
    want = s->offset - s->base->offset;
    size = s->size;
    pos = 0;
    found = 0;
    for (r = init->list; r && !found; r = r->next) {
        switch (r->kind) {
        case 1: {
            int n;
            for (n = recCount(r); n > 0; n--) {
                if (pos <= want && want + size <= (int)recSize(r) + pos) {
                    found = 1;
                    break;
                }
                pos += recSize(r);
            }
            break;
        }
        case 2:
            if (pos == want && s->size == recAsize(r)) {
                tagSSR *ts = SsrInitSymLookup(f, ssr, recField8(r));
                tagSYM *be = SSGetBESym(ts);
                char *state = tls_0;
                __assume(state != 0);
                if (be || *(int *)(state + 0xebc0) == 0) {
                    int roff = recOffset(r);
                    if (ts->cls == 4)
                        return 0;
                    a = SymMakeUserVar(ts);
                    if (roff < 0)
                        return 0;
                    if (roff)
                        a = SymMakeEquiv(a, s->size, *(TupleType *)s, roff);
                    return Tuple::MakeDataAddr(SymAddressOpcode[a->kind], a);
                }
            }
            pos += recAsize(r);
            break;
        case 8:
            pos += recField8(r);                    // r->skip
            break;
        case 16:
            pos += recSize(r);
            break;
        case 22:
            pos += recAsize(r);
            break;
        default:
            __assume(0);
        }
    }
    if (!found)
        return 0;
    {
        unsigned char *p;
        unsigned char buf[8];
        int valKind = recField8(r);
        if (valKind == 6) {
            unsigned n;
            want -= pos;
            if ((int)recSize(r) <= want)
                assert(g_10027cc0, 0x28de);
            n = recSize(r) - want;
            if (n >= 8)
                n = 8;
            memcpy(buf, recInl(r) + want, n);
            p = buf;
        } else {
            switch (recSize(r)) {
            case 1: case 2: case 4: case 8:
                p = recInl(r) + (want - pos);
                break;
            default:
                __assume(0);
            }
        }
        if (isInt)
            return Tuple::MakeIntConst(ty, *(__int64 *)p);
        if ((ty.bits & 0xfff) == 4) {
            float fv = *(float *)p;
            c = Tuple::MakeFloatConst(ty, *(__int64 *)&fv);
        } else {
            double dv = *(double *)p;
            c = Tuple::MakeFloatConst(ty, *(__int64 *)&dv);
        }
        if (s->fl7 & 0x80)
            MscFloatConst(c, 0);
        return c;
    }
}


