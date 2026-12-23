// Loads the elements of a vector from separate addresses and builds the vector.
//
// The public name of the function has an int where the code uses a Tuple * (the
// 4th argument); it is cast where it is used. The type checks of the two-element
// case go to helpers that are not reconstructed; they are declared by address.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class TupleType {
public:
    // The original reads the size as a 16-bit word and masks it with 0xfff
    // (`mov ax,[...] / and ax,cx`), so the size is a 12-bit field.
    union {
        unsigned bits;
        struct { unsigned short size : 12; unsigned short base : 4; };
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return size; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned int, unsigned char);
    static Tuple *PrependSrc(Tuple *, Tuple *);
};

namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    _Ty &operator[](unsigned i) { return _Myfirst[i]; }
};
}

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
unsigned __fastcall ItfNewPAS(unsigned, long, unsigned);

extern TupleType g_103f38c4;
extern TupleType g_103fa87c;
extern TupleType g_103fa894;
extern TupleType g_103fa898;
extern TupleType g_103fa89c;

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > BaseVector;

void __fastcall sub_10254da0(BaseVector &, Tuple *, int, Tuple *, int);
void __fastcall sub_10254e90(BaseVector &, Tuple *, int, Tuple *, int);
void __fastcall sub_10178da0(BaseVector &, Tuple *, int, Tuple *, int);

// @ 0x101777d0 open 88% regalloc: the original is profile-split (two-element type chain cold at 0x102e07e3/0x102e07f8), so count, t and &bases land in other registers and the frame is 8 bytes instead of 0xc; its LTCG dead arguments (match's isa, MakeTmpIntrinsic's insert, the sub_ helpers') cannot come back in a file-only link
Tuple *__fastcall VECT_CgMdLoadNoncontiguous(BaseVector &bases, Tuple *t, int width,
                                             int where, int stride, ISA_AVAILABILITY isa)
{
    int count = (int)(bases._Mylast - bases._Myfirst);
    TupleType &type = t->type;
    // Two-element vectors of a few types have their own builders.
    if (count == 2) {
        if (TupleType::EquivType(type, g_103f38c4)) {
            sub_10254da0(bases, t, 0, (Tuple *)where, 0);
            return (Tuple *)where;
        }
        if (TupleType::EquivType(type, g_103fa87c) ||
            TupleType::EquivType(type, g_103fa894)) {
            sub_10254e90(bases, t, 0, (Tuple *)where, stride);
            return (Tuple *)where;
        }
        if (TupleType::EquivType(type, g_103fa898) ||
            TupleType::EquivType(type, g_103fa89c)) {
            sub_10178da0(bases, t, 0, (Tuple *)where, stride);
            return (Tuple *)where;
        }
    }
    // The general case: the intrinsic that builds the vector, then one load of
    // each element into it.
    TupleType vector = VECT_CgVectorizeType(type, width, 0);
    unsigned short op = vectorOpcodeTable.match(0x56c, type, type, width, isa);
    Tuple *instr = Tuple::MakeTmpIntrinsic(op, vector, Tuple::InsertBefore, t);
    width = 0;
    if (count <= 0)
        return instr;
    int offset = 0;
    for (int i = 0; i < count; i++) {
        unsigned pas = ItfNewPAS(t->src->field_28, offset, type.Size());
        Tuple *address = Tuple::MakeIndir(0x4fe, type, 0, 0, bases[i], 0, pas, 0xff);
        Tuple *value = Tuple::MakeTmpUnary(0x512, type, address, Tuple::InsertBefore, instr);
        Tuple *shift = Tuple::MakeTmpUnary(0x50d, type, value->dst, Tuple::InsertBefore, instr);
        Tuple::PrependSrc(instr, shift->dst);
        offset += stride;
    }
    return instr;
}
