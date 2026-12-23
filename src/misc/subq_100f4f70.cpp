// The SYM of a read-only data constant holding an OPFCONST value (misc.obj).
struct tagSYM;
struct tagSSR;
struct INITIL;

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned typeBits;            // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    union { tagSYM *sym; double value; };   // 0x24
};
#pragma pack(pop)

struct tagSSR {
    char field_0[4];
    char *base;                   // 0x04
};
struct tagSYM {
    char field_0[0x0c];
    tagSSR *ssr;                  // 0x0c
    char field_10[0x10];
    unsigned field_20;            // 0x20
    char field_24[4];
    unsigned key;                 // 0x28
};
struct INITIL {
    int field_0;
    INITIL *sub;                  // 0x04
    int type;                     // 0x08
    unsigned short size;          // 0x0c
    int field_e;                  // 0x0e
    int field_12;
    int field_16;
    int field_1a;                 // 0x1a
};

class TupleType {
public:
    unsigned bits;
};

extern void *global_symtab_lock;
extern char Symtab0[];
extern char g_100186fc[];
extern char g_100186f0[];
extern char g_10028858[];

char *getmem(unsigned, unsigned);
void MscRoundFloatToSize(Tuple *);
void *AcquireExclusive(void *);
void Release(void *);
tagSYM *MscFindFloatConst(double *, unsigned);
void InterlockedSaturatedAdd16(unsigned short *, int);
tagSYM *SymMakeEquiv(tagSYM *, unsigned, TupleType, int);
tagSYM *newnametabwithname(char *, void *, int, unsigned, int, int, int, unsigned, int, int, int);
void MscAddFloatConstSsr(double *, tagSYM *, unsigned);
INITIL *new_init(int);
void put_init(INITIL *);
tagSYM *putsym(void *, tagSYM *, int);
tagSYM *SymMakeUserVar(tagSYM *);
int FMrt_r4(double *, float *);
void assert(const char *, unsigned);
void warning(int, unsigned);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);

// @ 0x100f4f70 open 75%
tagSYM *__fastcall MscFloatConst(Tuple *c, bool warn)
{
    tagSYM *s;
    INITIL *d, *ii;
    unsigned size;
    unsigned nameLen;
    char *nm;
    float fv;
    double dv;

    MscRoundFloatToSize(c);
    void *lock = global_symtab_lock;
    AcquireExclusive(lock);
    size = c->typeBits & 0xfff;
    s = MscFindFloatConst(&c->value, size);
    if (s) {
        InterlockedSaturatedAdd16((unsigned short *)(s->ssr->base + 0x5d), 1);
        Release(lock);
    } else {
        nameLen = size * 2 + 9;
        nm = (char *)getmem(5, nameLen);
        if (size == 8) {
            dv = c->value;
            sprintf_s(nm, nameLen, g_100186fc, ((unsigned *)&dv)[1], ((unsigned *)&dv)[0]);
        } else {
            if (size != 4)
                assert(g_10028858, 0x1ba6);
            if (FMrt_r4(&c->value, &fv) != 0) {
                if (warn)
                    warning(2, 0x2f4);
            }
            sprintf_s(nm, nameLen, g_100186f0, *(unsigned *)&fv);
        }
        s = newnametabwithname(nm, Symtab0, 5, size, 4, 4, 1, 0x1a0, 0, 0, 1);
        s->field_20 &= 0xffffdfff;
        MscAddFloatConstSsr(&c->value, s, size);
        d = new_init(0);
        d->field_e = 0;
        d->field_12 = s->key;
        ii = new_init(1);
        d->sub = ii;
        ii->field_1a = 1;
        ii->type = 5;
        ii->size = (unsigned short)(c->typeBits & 0xfff);
        memcpy((char *)ii + 0xe, &dv, size);
        put_init(d);
        s = SymMakeUserVar(putsym(Symtab0, s, 1));
    }
    TupleType type;
    type.bits = c->typeBits;
    return SymMakeEquiv(s, size, type, 0);
}
