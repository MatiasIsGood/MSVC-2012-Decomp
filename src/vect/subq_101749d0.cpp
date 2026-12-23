// @ 0x101749d0 open 32% partial: only the entry (two map allocations, promoted-bit vector 0x21, the f->field_3c chain limit) and the outer tuple loop with VECT_IsAddressInstruction / VECT_ScalarIsInvariantUserVar / SbvTestBit / exists are sketched; the opcode/kind gates, the map insert + VECT_CgVectorizeType + MakeTmpVar + SbvSetBit tail and the ISA_AVAILABILITY gate are not reconstructed
// VECT_ScalarPromote_BeforeCommit from vect.obj: marks the scalar tuples of a
// block that have to be promoted to vector user variables before commit.
#include "tuple.h"

struct tagFUNC;
struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;      // 0x18
    char pad_1c[4];
    unsigned field_20;      // 0x20
};

enum ISA_AVAILABILITY {
    ISA_NONE = 0,
    ISA_SSE2 = 1,
    ISA_AVX = 2,
};

struct VectTls {
    char pad_0[0xf5c8];
    void *map1;             // 0xf5c8
    void *map2;             // 0xf5cc
    void *promotedBits;     // 0xf5d0
};
extern __declspec(thread) VectTls tls_0;

extern const unsigned long RegAttrib[];
extern const unsigned long Opcode_dope[];
extern const unsigned char Opcode_oprnum[];

void *__fastcall BvAllocPbv(unsigned pool);
bool __fastcall VECT_IsAddressInstruction(Tuple *t);
bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *other);
bool __fastcall VECT_CgMdUseSetIntrinsic(Tuple *t, Tuple *operand);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
bool __fastcall SbvTestBit(void *bv, unsigned bit);
void __fastcall SbvSetBit(void *bv, unsigned bit);
int __fastcall exists(unsigned op, TupleType type);
Tuple *__fastcall MakeTmpVar(TupleType *);

struct VectMap {
    char field_0;
    Tuple *field_1;
    Tuple *field_5;
    Tuple *field_9;
};

void __fastcall VECT_ScalarPromote_BeforeCommit(tagFUNC *f, Tuple *t, int flag, ISA_AVAILABILITY &isa)
{
    VectTls *tls = &tls_0;
    (void)t;
    (void)flag;
    (void)isa;

    // The two int -> (Tuple*, Tuple*) maps of this pass and the promoted-bit vector.
    tls->map1 = 0;
    tls->map2 = 0;
    void *bits = BvAllocPbv(0x21);
    ((unsigned char *)bits)[4] = 0x21;
    tls->promotedBits = bits;

    Tuple *limit = *(Tuple **)((char *)((Tuple *)((char *)f + 0x3c))->src + 0x28);
    for (Tuple *p = *(Tuple **)((char *)(((Tuple *)((char *)f + 0x3c))->sym) + 0x28); p != limit; p = p->next) {
        if (!(p->flags & 1))
            continue;
        if (p->opcode == 0x529)
            continue;
        if (!VECT_IsAddressInstruction(p))
            break;
        Tuple *a = p->src;
        while (a) {
            if (a->kind == 2) {
                if ((1u << a->kind) & 6) {
                    if ((1u << a->kind) & 6 && a->sym->definition) {
                        Tuple *def = (Tuple *)a->sym->definition;
                        if (def->prev && def->prev->dst && (def->prev->dst->kind == 0x1f))
                            break;
                    }
                }
                if (!(p->field_14 & 0xfffffffc) || !p->prev)
                    break;
                if (!exists(0x56b, p->type))
                    break;
                Tuple *def = p->prev;
                if (VECT_ScalarIsInvariantUserVar(p, def)) {
                    if (SbvTestBit(*(void **)((char *)((Tuple *)((char *)f + 0x3c))->dst + 0x60), (unsigned)a->sym->field_20))
                        break;
                }
                (void)def;
            }
            a = a->next;
        }
    }
}
