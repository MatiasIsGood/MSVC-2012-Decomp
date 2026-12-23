// build: /EHs-c-
// build: /Zc:wchar_t-
// misc.obj, main.obj and gz.obj: the float constant interning, the last flow-graph
// pass and the uninitialized-use runtime check.
#include <string.h>
#include "real_constant.h"

struct tagSYMBOL;
struct tagSYM;
struct RTCFRAMEDESC;

class TupleType {
public:
    unsigned bits;      // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    void *block;                // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;
    union {
        s_realt real;           // 0x24
        struct {
            tagSYM *sym;        // 0x24
            int field_28;       // 0x28
            int field_2c;       // 0x2c
        };
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;

    unsigned short Size() const { return (unsigned short)(type.bits & 0xfff); }

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *sym);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, unsigned char cond,
                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
};

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

#pragma pack(push, 1)
struct tagSYM {
    int field_0;             // 0x00
    tagSYMBOL *field_4;      // 0x04
    char field_8[4];         // 0x08
    tagSYM *field_c;         // 0x0c
};

struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;      // 0x04
    int field_8;             // 0x08
    tagSYMBOL *field_c;      // 0x0c
    char field_10[0x10];
    unsigned field_20;       // 0x20
    char field_24[4];
    int field_28;            // 0x28
    char field_2c[0x31];
    volatile unsigned short priority; // 0x5d
};

// The runtime-check frame descriptor of a symbol.
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;       // 0x00
    Tuple *name;             // 0x04
    int field_8;             // 0x08
    RTCFRAMEDESC *next;      // 0x0c
};

// A symbolic initializer record: the value of a constant starts at 0xe.
struct initil {
    int kind;                // 0x00
    initil *subrecord;       // 0x04
    int field_8;             // 0x08
    union {
        struct {
            int field_c;     // 0x0c: the outer record's key
            unsigned long value; // 0x10
        };
        struct {
            unsigned short size; // 0x0c
            s_realt real;    // 0x0e
            int count;       // 0x1a
        };
    };
};
#pragma pack(pop)

tagSYM *__fastcall MscFindFloatConst(s_realt *value, int size);
unsigned short __fastcall InterlockedSaturatedAdd16(volatile unsigned short *counter, unsigned short increment);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *buf, unsigned int size, const char *fmt, ...);
tagSYMBOL *__fastcall newnametabwithname(char *name, void *tab, unsigned kind, long size,
                                        unsigned short type, int pool, int storage, int flags,
                                        int alignment, int insert, int);
void MscAddFloatConstSsr(s_realt *value, tagSYMBOL *symbol, int size, long);
initil *__fastcall new_init(int type);
initil *__fastcall put_init(initil *init, tagSYMBOL *sym);
tagSYMBOL *__fastcall putsym(void *tab, tagSYMBOL *sym, int flags);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, unsigned long size, TupleType type, long off);
void __cdecl warning(unsigned level, int code, ...);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);
void MscRoundFloatToSize(Tuple *t);
extern "C" int __fastcall _FMrt_r4(const s_realt *src, float *out);
extern void *Symtab0;

// @ 0x100f4f70 open 91%
tagSYM *__fastcall MscFloatConst(Tuple *t, bool b)
{
    s_realt value;
    MscRoundFloatToSize(t);
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    tagSYM *sym = MscFindFloatConst(&t->real, t->Size());
    if (sym) {
        InterlockedSaturatedAdd16(&((tagSYMBOL *)sym->field_c->field_4)->priority, 1);
    } else {
        unsigned len = t->Size() * 2 + 9;
        char *buf = getmem(5, len);
        if (t->Size() == 8) {
            value.value = t->real.value;
            sprintf_s(buf, len, "__real@%.8x%.8x", ((unsigned *)&value.value)[1], ((unsigned *)&value.value)[0]);
        } else if (t->Size() == 4) {
            if (_FMrt_r4(&t->real, (float *)&value.value) && b)
                warning(2, 0x2f4);
            sprintf_s(buf, len, "__real@%.8x", *(unsigned *)&value);
        } else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1ba6);
            if (b)
                warning(2, 0x2f4);
        }
        tagSYMBOL *symbol = newnametabwithname(buf, Symtab0, 5, t->Size(), 4, 4, 1, 0x1a0, 0, 0, 1);
        symbol->field_20 &= ~0x2000;
        MscAddFloatConstSsr(&t->real, symbol, t->Size(), (long)buf);
        initil *init = new_init(0);
        init->field_c = 0;
        init->value = symbol->field_28;
        init->subrecord = new_init(1);
        init->subrecord->count = 1;
        init->subrecord->field_8 = 5;
        init->subrecord->size = (unsigned short)t->Size();
        memcpy(&init->subrecord->real, &value, t->Size());
        put_init(init, symbol);
        sym = SymMakeUserVar(putsym(Symtab0, symbol, 1));
    }
    lock->Release();
    return SymMakeEquiv(sym, t->Size(), t->type, 0);
}

// main.obj: the last flow-graph pass of a function.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags_e4;       // 0xe4
};

enum FG_MERGE_ENUM { FG_MERGE_2 = 2 };

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_1073c;

void __fastcall FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void __fastcall PogoOptAnnotationDirectedCodeMotion(tagFUNC *);
void __fastcall PogoOptCodeMotion(tagFUNC *);
void __fastcall FgCodeMotion(tagFUNC *);
int __fastcall MdmOptimizeProlog(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *);
