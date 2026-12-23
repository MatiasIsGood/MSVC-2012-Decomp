// Widen converts fed by a load: replicate the pure tree of the load's base, rebuild the
// converted value and hang the new tuples after it (vect_cg.obj).
#include <utility>

struct tagSYM;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };          // 0x24
    union { int field_28; tagSYM *reg; tagBLOCK *start; };   // 0x28
    union { int field_2c; tagSYM *indirect; };           // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
extern "C" void __fastcall SduReplicatePureTree(tagSYM *, Tuple **, Tuple **);
extern "C" void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);
extern "C" Tuple *__fastcall MakeIntConst(TupleType, __int64);
extern "C" Tuple *__fastcall MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                          void (__fastcall *)(Tuple *, Tuple *), Tuple *);
extern "C" Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *,
                                         void (__fastcall *)(Tuple *, Tuple *), Tuple *);
extern "C" Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *,
                                      unsigned, unsigned char);
extern "C" Tuple *__fastcall Copy(Tuple *, int);
extern "C" void __fastcall ChangeLeafType(Tuple *, TupleType);
extern "C" void __fastcall InsertAfter(Tuple *, Tuple *);

// @ 0x10177450 open 90%
std::pair<Tuple *, Tuple *> __fastcall VECT_WidenConverts_FeedLd(Tuple *t, int n)
{
    Tuple *list, *out;
    SduReplicatePureTree((tagSYM *)t->src->src->sym, &list, &out);
    InsertListAfter(t, list, 0);
    Tuple *tmp = out->dst;
    int width = 8;
    Tuple *value = MakeIntConst(tmp->type, n / width);
    Tuple *binary = MakeTmpBinary(0x52c, tmp->type, tmp, value, InsertAfter, out);
    Tuple *copy = Copy(binary->dst, 0);
    ChangeLeafType(copy, t->src->src->type);
    Tuple *indir = MakeIndir(0x4fe, t->src->type, 0, 0, copy, 0, t->src->field_28, 0xff);
    Tuple *unary = MakeTmpUnary(0x512, t->type, indir, InsertAfter, binary);
    for (Tuple *p = list; p != out->next; p = p->next)
        p->field_14 = t->field_14;
    binary->field_14 = t->field_14;
    unary->field_14 = t->field_14;
    return std::pair<Tuple *, Tuple *>(t->dst, unary->dst);
}
