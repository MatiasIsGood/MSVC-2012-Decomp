// Special cases of comparing two leaves: x cmp x, constant comparisons, address
// comparisons and unsigned-vs-zero tests. Fills in the operands of the folded compare.
struct tagSYM;
struct tagMOD;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    int field_0;             // 0x00
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    unsigned char field_e;
    unsigned char condition; // 0x0f
    TupleType type;          // 0x10
    int field_14;            // 0x14
    Tuple *prev;             // 0x18
    int field_1c;            // 0x1c
    int line;                // 0x20
    tagSYM *sym;             // 0x24
    int field_28;            // 0x28
    int field_2c;            // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;   // 0x08
    char field_9[3];
    tagSYM *base;            // 0x0c
    char field_10[0x14];
    unsigned size;           // 0x24
    long offset;             // 0x28
};

struct tagMOD {
    char field_0[0x394];
    unsigned field_394;      // 0x394
};
extern __declspec(thread) tagMOD *tls_850;

int __fastcall FMcompare(int op, const __int64 *a, const __int64 *b);
unsigned char __fastcall GoptGetCondCode(Tuple *t);
int __fastcall FPMOperationIsAllowed(int);

// @ 0x10061da0 open 74%
unsigned char __fastcall GoptCompareSpecialCase(Tuple *cmp, __int64 *pb2, __int64 *pa, unsigned __int64 *pb,
                                                unsigned __int64 *unused, unsigned char *pSigned)
{
    Tuple *s0 = cmp->src;
    Tuple *s1 = s0->next;
    unsigned char found = 0;
    unsigned char sgn = 0;
    __int64 a = 0, b = 0, c = 0;
    Tuple *use;
    Tuple *dummy;
    unsigned char cc;

    do {
        if (((cmp->type.bits & 0xf000) != 0x5000 || !(tls_850->field_394 & 0x80000000)) &&
            !Tuple::CmpLeafs(s0, s1)) {
            a = 1;
            b = 1;
            c = 1;
            sgn = ((cmp->type.bits >> 12) & 0x1f) == 6 ? 1 : 0;
            found = 1;
            break;
        }
        if (s0->kind == 8 && s1->kind == 8) {
            use = Tuple::FindUseSym(cmp, (tagSYM *)cmp->dst->sym, &dummy);
            cc = use->kind == 0x10 ? use->condition : use->type.bits & 0xf;
            sgn = 0;
            if (cc == 1 || cc == 2) {
                a = FMcompare(1, (__int64 *)&s0->sym, (__int64 *)&s1->sym);
                b = 1;
                c = 1;
                found = 1;
                break;
            }
            if (cc == 3) {
                int r = (int)FMcompare(2, (__int64 *)&s0->sym, (__int64 *)&s1->sym);
                a = r;
                b = c = (r == 0);
                found = 1;
                break;
            }
            if (cc == 4) {
                int r = (int)FMcompare(5, (__int64 *)&s0->sym, (__int64 *)&s1->sym);
                b = c = r;
                a = r == 0;
                found = 1;
                break;
            }
            if (cc == 5) {
                int r = (int)FMcompare(4, (__int64 *)&s0->sym, (__int64 *)&s1->sym);
                b = c = r;
                a = r == 0;
                found = 1;
                break;
            }
            if (cc == 6) {
                int r = (int)FMcompare(3, (__int64 *)&s0->sym, (__int64 *)&s1->sym);
                a = r;
                b = c = (r == 0);
                found = 1;
                break;
            }
        }
        s0 = cmp->src;
        if (s0->kind == 4) {
            if (s1->kind == 6 && s1->field_28 == 0 && s1->field_2c == 0) {
                sgn = 0;
                GoptGetCondCode(cmp);
                a = 1;
                b = 0;
                c = 0;
                found = 1;
                break;
            }
            if (s0->next->kind == 4) {
                tagSYM *x = (tagSYM *)s0->sym;
                tagSYM *y = (tagSYM *)s0->next->sym;
                if (x->base == y->base) {
                    sgn = 0;
                    GoptGetCondCode(cmp);
                    a = x->offset;
                    b = y->offset;
                    c = y->offset;
                    found = 1;
                    break;
                }
                if ((x->storage == 3 || x->storage == 4 || x->storage == 5 || x->storage == 6 ||
                     y->storage == 3 || y->storage == 4 || y->storage == 5 || y->storage == 6) &&
                    x->base->offset <= x->offset && x->offset + x->size <= x->base->offset + x->base->size &&
                    x->offset != x->base->size &&
                    y->base->offset <= y->offset && y->offset + y->size <= y->base->offset + y->base->size &&
                    y->offset != y->base->size) {
                    cc = GoptGetCondCode(cmp);
                    if (cc == 1 || cc == 2) {
                        sgn = 0;
                        a = 0;
                        b = 1;
                        c = 1;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if ((cmp->type.bits & 0xf000) != 0x2000)
            break;
        sgn = 0;
        use = Tuple::FindUseSym(cmp, (tagSYM *)cmp->dst->sym, &dummy);
        cc = use->kind == 0x10 ? use->condition : use->type.bits & 0xf;
        if (cc == 3 || cc == 6) {
            if (s1->kind != 6 || s1->field_28 != 0 || s1->field_2c != 0)
                break;
            a = 1;
            b = 0;
            c = 0;
        } else if (cc == 4) {
            if (s0->kind != 6 || s0->field_28 != 0 || s0->field_2c != 0)
                break;
            a = 0;
            b = 1;
            c = 1;
        } else if (cc == 5) {
            if (s0->kind != 6 || s0->field_28 != 0 || s0->field_2c != 0)
                break;
            a = 0;
            b = 1;
            c = 1;
        } else {
            break;
        }
        found = 1;
    } while (0);
    *pa = a;
    *pb = b;
    *pb2 = c;
    *pSigned = sgn;
    return found;
}
