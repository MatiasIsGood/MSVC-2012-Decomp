// LurInitialReductionCode (lur.obj): the first code of a strength reduction: for every reduction of the loop
// (a list hanging at +0x58 of the loop's +0x40) and every entry of the thread's list of that number (at +0xf05c of
// the thread's block), the destination of the reduction's instruction gets a constant of its type (the float zero for
// a float, the integer 0 otherwise) defined as a load of a copy of the entry's tuple, inserted before the loop's
// tuple at +0x20 of +0x10.
struct s_realt { int words[3]; };
extern s_realt Flzero;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // A copy constructor of its own: TupleType arguments are copy-constructed into their stack slot.
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char pad_d[3];
    TupleType type;                 // 0x10
    unsigned char pad_14[0x30 - 0x14];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

// An entry of the thread's lists: the tuple to copy, and the next entry at +8.
struct Entry {
    Tuple *tuple;                   // 0x00
    unsigned char pad_4[4];         // 0x04
    Entry *next;                    // 0x08
};

// A reduction of the loop: its instruction and the next reduction.
struct Reduction {
    unsigned char pad_0[4];         // 0x00
    Tuple *instr;                   // 0x04
    unsigned char pad_8[4];         // 0x08
    Reduction *next;                // 0x0c
};

struct LoopBody {
    unsigned char pad_0[0x20];
    Tuple *field_20;                // 0x20: where a new tuple goes before
};

struct Reductions {
    unsigned char pad_0[0x58];
    Reduction *field_58;            // 0x58: the reductions of the loop
};

struct tagLOOP {
    unsigned char pad_0[0x10];
    LoopBody *field_10;             // 0x10
    unsigned char pad_14[0x40 - 0x14];
    Reductions *field_40;           // 0x40
};

extern __declspec(thread) unsigned char tls_8[];      // the thread's block

// @ 0x101b2b10 open 84% frame: the original keeps the list's index strengthened (0xf054 + 4 * i) in ebx and in a
// slot, and the thread's block at +8 in another slot, and reads the entry as [ebx + eax]; this build
// strength-reduces the index into a pointer to the entry (`add esi, 4`) and has a frame 8 bytes smaller,
// so `frame:align=pad` is refused. The reduction's instruction in ebx and its destination in esi were
// refused (`interferes`). The calls are the original's.
void __fastcall LurInitialReductionCode(tagLOOP *loop)
{
    int i = 0;
    for (Reduction *r = loop->field_40->field_58; r; r = r->next, i++) {
        Tuple *instr = r->instr;
        for (Entry *e = *(Entry **)&tls_8[0xf054 + 4 * i]; e; e = e->next) {   // +0xf05c: the reduction lists, by number
            Tuple *dst = instr->dst;
            TupleType type = dst->type;
            Tuple *c = (type.bits & 0x1f000) == 0x5000 ? Tuple::MakeFloatConst(type, &Flzero)
                                                        : Tuple::MakeIntConst(type, 0);
            Tuple *copy = Tuple::Copy(e->tuple, MEMPOOL_DEFAULT);
            Tuple::MakeUnary(0x510, dst->type, c, copy, Tuple::InsertBefore, loop->field_10->field_20);
        }
    }
}
