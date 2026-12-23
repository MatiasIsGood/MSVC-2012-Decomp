// @ 0x1014ee70 open 44%
// CgiBestMemcmpExpansionMethod from cgintrin.obj: picks the cheapest expansion of
// an intrinsic memcmp given the width of the elements and the arguments.

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // +0x08
    char field_9[11];
    int lifetime;                   // +0x14
};

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *field_0;                  // +0x00
    Tuple *next;                    // +0x04
    int opcode;                     // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char field_e;          // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    void *block;                    // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    union { __int64 ival; struct { int field_28; int field_2c; }; };  // +0x28
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4, tls_1073c;

int CgiCanIntegrateJcc(Tuple *, Tuple **, Tuple **, unsigned char *);
int CgiCanUseComparison(Tuple *, Tuple **, Tuple **, unsigned char *);
int CgiCanReturnDifference(Tuple *, int *);
unsigned __int64 CgiEstimateUnrolledCount(unsigned __int64, unsigned __int64);
extern "C" __int64 allmul(__int64, __int64);

int __fastcall CgiBestMemcmpExpansionMethod(Tuple *instr, Tuple **args, int width, int convert,
                                            int *length, int *stride, Tuple **compare, Tuple **consumer)
{
    Tuple *t = args[2];
    *consumer = 0;
    *compare = 0;
    *length = 0;
    *stride = 0;
    unsigned char condition = 0;
    if (!tls_dcf4 || FWvmSafe.value || t->kind != 7 || tls_1073c == 1)
        return 0;
    __int64 value = t->ival;
    if (value == 0) {
        __int64 count = CgiEstimateUnrolledCount((__int64)width * value, 0);
        (void)count;
        return 0;
    }
    Tuple *dst = instr->dst;
    if (!((1u << dst->kind) & 6) || dst->sym->kind != 3)
        return 0;
    if (CgiCanIntegrateJcc(instr, compare, consumer, &condition)) {
        *stride = 3 + (condition == 2);
        *length = 1;
        return 0;
    }
    if (CgiCanUseComparison(instr, compare, consumer, &condition))
        return 0;
    if (CgiCanReturnDifference(instr, (int *)t->field_28))
        *stride = 1;
    return 0;
}
