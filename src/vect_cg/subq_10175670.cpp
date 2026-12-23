// @ 0x10175670 open 50% regalloc: the first half is decoded from the listing (VECT_CgGetMemoryOperationWidth(value, store->field_3c->type at 0xa0), VECT_CgVectorizeType, VECT_CgGetVectorSource, the memWidth<width 0x514 temp, VECT_ContiguousMemoryAccess, and the contiguous path with match(0x513), two 0x50d temps, ItfNewPAS/MakeSymSet and MakeIntrinsic, then Unlink); the non-contiguous tail (GetLastSubscript, MakeTmpVar, vector<Tuple*,UTCPoolAllocator<8>>, SduReplicatePureTree/InsertListAfter, ItfNewPAS, MakeIndir 0x4fe, VECT_CgMdStoreNoncontiguous) is only approximate; c2 uses a 0x20 frame where the original has 0x3c and assigns registers differently, and the profile's block order is not reproduced
enum ISA_AVAILABILITY { ISA_NONE = 0 };
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned b) : bits(b) {}
    unsigned Kind() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;               // 0
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned field_1c;
    unsigned short line;        // 0x20
    unsigned short field_22;
    tagSYM *sym;                // 0x24
    tagSYM *reg;                // 0x28
    tagSYM *indirect;           // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;
    unsigned field_3c;          // 0x3c
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeSymSet(void *);
    static Tuple *MakeIndir(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, Tuple *, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void Unlink(Tuple *t);
    static void ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
};
struct LookupState {
    char field_0[0x3c];
    struct MemRecord *field_3c;    // 0x3c
};
struct MemRecord {
    char field_0[0xa0];
    TupleType type;               // 0xa0
};
struct SubscriptInfo { char pad[0x20]; int factor; };

unsigned __fastcall VECT_CgGetMemoryOperationWidth(Tuple *, TupleType);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
Tuple *__fastcall VECT_CgGetVectorSource(Tuple *);
int __fastcall VECT_ContiguousMemoryAccess(Tuple *, Tuple *);
unsigned __fastcall match(unsigned, TupleType, int);
void *__fastcall ItfNewPAS(tagSYM *, unsigned, int);
SubscriptInfo *__fastcall GetLastSubscript(int);
void __fastcall SduReplicatePureTree(Tuple *, Tuple **, Tuple **);
void __fastcall InsertListAfter(Tuple *, Tuple *, int);
void __fastcall VECT_CgMdStoreNoncontiguous(Tuple *, Tuple **, Tuple *);

template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T, class A> class vector {
public:
    T *first, *last, *limit;
    vector();
    void _Tidy();
};
}

void __fastcall VECT_GenStoreIntrinsic(Tuple *store, Tuple *value, int width, ISA_AVAILABILITY isa)
{
    LookupState *state = (LookupState *)store;
    unsigned memWidth = VECT_CgGetMemoryOperationWidth(value, state->field_3c->type);
    TupleType vt;
    Tuple *vs;
    VECT_CgVectorizeType(value->type, memWidth, &vt);
    vs = VECT_CgGetVectorSource(value->src);
    Tuple *tmp1 = 0;
    if ((int)memWidth < width) {
        tmp1 = Tuple::MakeTmpUnary(0x514, TupleType(memWidth), vs, Tuple::InsertBefore, value);
        vs = tmp1->dst;
    } else if (VECT_ContiguousMemoryAccess(value, store)) {
        Tuple *dstSrc = value->dst->src;
        unsigned m = match(0x513, value->type, memWidth) & 0xffff;
        tmp1 = Tuple::MakeTmpUnary(0x50d, dstSrc->type, dstSrc, Tuple::InsertBefore, value);
        Tuple *tmp2 = Tuple::MakeTmpUnary(0x50d, vs->type, vs, Tuple::InsertAfter, tmp1);
        void *pas = ItfNewPAS(value->dst->reg, memWidth & 0xfff, 0);
        Tuple *symset = Tuple::MakeSymSet(pas);
        Tuple::MakeIntrinsic(m, symset, TupleType(memWidth), tmp1->dst, tmp2->dst, Tuple::InsertAfter, tmp2);
        Tuple::Unlink(value);
        return;
    }
    SubscriptInfo *sub = GetLastSubscript(value->field_14);
    Tuple *tmpVar = Tuple::MakeTmpVar(vs->type);
    Tuple::MakeUnary(0x510, vs->type, vs, tmpVar, Tuple::InsertBefore, value);
    int count = (memWidth / (value->type.bits & 0xfff)) / 8;
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > list;
    for (int i = 1; i < count; ++i) {
        Tuple *rep;
        SduReplicatePureTree((Tuple *)value->dst->src->sym, &rep, 0);
        InsertListAfter(value->prev, rep, 0);
        Tuple *pas = (Tuple *)ItfNewPAS(value->dst->reg, tmpVar->type.bits & 0xfff, (sub->factor * i));
        Tuple *ind = Tuple::MakeIndir(0x4fe, tmpVar->type, 0, list.first[i], 0, 0);
        list.first[i] = ind;
    }
    list.first[0] = value->dst;
    VECT_CgMdStoreNoncontiguous(value, list.first, 0);
    list._Tidy();
}




