// Makes the assumption block that bounds an inner loop's variable by its limit.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeBlock();
    static Tuple *MakeSymSimple(tagSYM *);
    static Tuple *MakeTmpQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagSYMBOL;
struct tagSYM { TupleType type; };
extern TupleType g_103e81dc;
// @ 0x101d9920 forced conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; frame align on
Tuple *__fastcall OmpMakeInnerLoopAssume(unsigned char kind, tagSYM *var, tagSYM *limit)
{
    Tuple *except = Tuple::MakeExcept(0x58d, g_103e81dc);
    Tuple *block = Tuple::MakeBlock();
    except->field_3c = (int)block;
    Tuple *test = Tuple::MakeTmpCompare(0x53d, var->type, Tuple::MakeSymSimple(var), Tuple::MakeSymSimple(limit), Tuple::InsertListAfter, block);
    Tuple *question = Tuple::MakeTmpQuestion(0x50d, g_103e81dc, test->dst, Tuple::MakeIntConst(g_103e81dc, 1), Tuple::MakeIntConst(g_103e81dc, 0),
                                             kind != 4 ? 6 : 5, Tuple::InsertListAfter, test);
    Tuple *assume = Tuple::MakeExcept(0x58e, g_103e81dc);
    Tuple::AppendSrc(assume, question->dst);
    Tuple::InsertListAfter(question, assume, 0);
    return except;
}
