// Concatenates the string arguments of a call into one memory copy.

class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    char pad_e[2];
    unsigned type;                                  // 0x10
    char pad_14[4];
    Tuple *prev;                                    // 0x18
    char pad_1c[8];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char pad_38[0x10];
    unsigned short intrinNum;                       // 0x48
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
extern int FWvmSafe;
extern unsigned g_103fa5bc;
extern unsigned g_103fa5e8;

typedef void (*CgiInsertion)(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *LoMakeTmpVarReg(unsigned);
Tuple *MakeUnary(unsigned long, unsigned, Tuple *, Tuple *, CgiInsertion, Tuple *);
Tuple *CgiStringEndMain(Tuple *, Tuple *, Tuple *);
int GetStringConst(Tuple *, Tuple **, int);
Tuple *MakeIntConst(unsigned, __int64);
Tuple *CgiMemcpy(Tuple *, Tuple *, Tuple *, int);

// @ 0x1014e1d0 open 19%
Tuple *__fastcall CgiStringCat(Tuple *t, Tuple **const args, int *count)
{
    Tuple *dst = t->dst;
    Tuple **argv = (Tuple **)args;
    int one = 1;
    Tuple *first = 0;
    Tuple *second = 0;
    Tuple *third = dst;
    if (dst != 0) {
        void **tls = (void **)__readfsdword(0x2c);
        if (*(int *)((char *)tls[tls_index] + 8 + 0xdcec) == 0 || FWvmSafe != 0) {
            // no WVM string handling
            third = dst;
        } else if (dst->kind == 0xb) {
            third = 0;
            first = dst;
            t->dst = 0;
            Tuple *tmp = LoMakeTmpVarReg(g_103fa5bc);
            void *state = tls[tls_index];
            MakeUnary(0x13b, *(unsigned *)((char *)state + 0xdca0), tmp, argv[0], InsertBefore, t);
            Tuple *end = CgiStringEndMain(t, tmp, first);
            argv[0] = end;
            if (GetStringConst(t, argv, second != 0)) {
                argv[2] = MakeIntConst(g_103fa5e8, 0);
                int n = one;
                int hi = n >> 31;
                int lo = n;
                argv[3] = MakeIntConst(g_103fa5e8, ((__int64)hi << 32) | (unsigned)lo);
                argv[4] = MakeIntConst(g_103fa5e8, ((__int64)hi << 32) | (unsigned)lo);
                if (*(int *)((char *)tls[tls_index] + 0xdcf4) != 0 && FWvmSafe == 0)
                    t->dst = first;
                t->intrinNum = 0xac;
                return CgiMemcpy(t, (Tuple *)args, third, 0);
            }
        }
    }
    return third;
}
