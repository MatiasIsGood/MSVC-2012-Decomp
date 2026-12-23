// ltcg.obj: LtcgDirective - write one LTCG directive ("/EXPORT:name", ...) and its parts.
// build: ltcg

#include <string.h>
#pragma intrinsic(strlen)

extern char g_100163d8[];   // "/EXPORT:"
extern char g_10016380[];   // "__t2m@"
extern char g_100176cc[];   // " "
extern char g_1001775c[];   // "\""
extern int g_103e7f8c;      // mbyte tracing enabled

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;

void __fastcall LtcgWriteMbyte(const char *, int);
int __fastcall UncStrIsUTF8(const char *);
bool __stdcall IsMSILSymbol(const char *);

// The body is here because the one-file LTCG link needs it to propagate the constants of the call in
// LtcgDirective into it (pos = 0, count = 3); with it the call passes only the string.
extern char *g_103e7f88;
__declspec(noinline) void __fastcall LtcgPatchMbyte(const char *str, int pos, int count)
{
    if (g_103e7f8c) {
        if (count) {
            do {
                g_103e7f88[pos] = *str;
                ++pos;
                ++str;
            } while (--count);
        }
    }
}

// @ 0x101006b0 forced 0,1,2,3,5,6,7,8,9,10,11,13,17,18,19,20,24,25,14,15,16,21,22,23,4/12
void __fastcall LtcgDirective(const char *a, char *b, const char *c, int d)
{
    if (memcmp(a, g_100163d8, 9) == 0 && IsMSILSymbol(b))
        return;
    if (memcmp(a, g_100163d8, 9) == 0 && strstr(b, g_10016380) == b)
        b += 6;
    LtcgWriteMbyte(a, strlen(a));
    if (g_103e7f8c && !DirectivesAreUTF8.value) {
        if (UncStrIsUTF8(a) || UncStrIsUTF8(b) || UncStrIsUTF8(c)) {
            char bom[3] = {'\xef', '\xbb', '\xbf'};
            DirectivesAreUTF8.value = 1;
            LtcgPatchMbyte(bom, 0, 3);
        }
    }
    if (d) {
        LtcgWriteMbyte(g_1001775c, 1);
        LtcgWriteMbyte(b, strlen(b));
        LtcgWriteMbyte(g_1001775c, 1);
    } else {
        LtcgWriteMbyte(b, strlen(b));
    }
    if (c)
        LtcgWriteMbyte(c, strlen(c));
    LtcgWriteMbyte(g_100176cc, 1);
}

// ---- sehgenw.obj ----

class Tuple;
struct tagFUNC;

struct FuncBlock {
    char field_0[0x1c];
    Tuple *first;              // 0x1c
};

struct FuncData {
    FuncBlock *blocks;         // 0x00
};

struct tagFUNC {
    char field_0[8];
    FuncData *field_8;         // 0x08
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned field_10;         // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    unsigned field_1c;         // 0x1c
    unsigned short field_20;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;              // 0x2c
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;
    int field_3c;              // 0x3c
    static Tuple *__fastcall FindNextInstr(Tuple *t);
};

// What an except tuple's field_3c points at.
struct ExceptData {
    int field_0;               // 0x00
    void *field_4;             // 0x04
    int field_8;               // 0x08
    int field_c;               // 0x0c
    struct TryInfo *tryInfo;   // 0x10
};

struct TryInfo {
    void *next;                // 0x00
    int field_4;               // 0x04
    struct EhInfo *info;       // 0x08
};

struct EhInfo {
    char field_0[0x14];
    int previousState;         // 0x14
};

int __fastcall WvmEhgPropagateEhStateTup(Tuple *t, int state);
unsigned long __fastcall MapOpcode(unsigned long opcode);

// @ 0x10182cd0 open 89% regalloc: the constant 0x54d is kept in edx across the label scan, where the original has edx for the operand pointer and compares with an immediate
void __fastcall WvmEhgPropagateEhState(tagFUNC *func)
{
    Tuple *t, *u, *p, *q;
    int changed;
    int state = -1;
    WvmEhgPropagateEhStateTup(func->field_8->blocks->first, state);
    do {
        changed = 0;
        for (t = func->field_8->blocks->first; t; t = t->next) {
            switch (t->opcode) {
            case 0x57a:
                t->opcode = MapOpcode(0x581);
                // fall through
            case 0x581:
                if (state != -2)
                    changed = WvmEhgPropagateEhStateTup(t, ((ExceptData *)t->field_3c)->field_8) || changed;
                break;
            case 0x57d: case 0x57e: case 0x57f:
            case 0x586: case 0x587: case 0x589: case 0x58b: case 0x58c:
                changed = WvmEhgPropagateEhStateTup(t, ((ExceptData *)t->field_3c)->tryInfo->info->previousState) || changed;
                break;
            default:
                if (t->kind == 0x1a) {
                    u = Tuple::FindNextInstr(t);
                    if (!u)
                        continue;
                    while (u->opcode == 0x54d)
                        u = Tuple::FindNextInstr(u);
                    switch (u->opcode) {
                    case 0x57d: case 0x57e: case 0x57f:
                    case 0x581: case 0x586: case 0x587:
                    case 0x589: case 0x58b: case 0x58c:
                        continue;
                    }
                    state = u->field_2c;
                    for (p = t->src; p; p = p->next) {
                        q = (Tuple *)p->field_10;
                        if (q->kind == 0x1d)
                            q = (Tuple *)q->field_1c;
                        if (q->opcode == 0x54d)
                            continue;
                        if (q->field_2c > state)
                            state = q->field_2c;
                    }
                    if (state != -2 && WvmEhgPropagateEhStateTup(t, state))
                        changed = 1;
                }
                break;
            }
        }
    } while (changed);
}

// ---- misc.obj ----

// The compiler's module state, reached through the thread block at TLS offset 8.
struct ModuleState {
    char field_0[0x398];
    unsigned field_398;        // 0x398
};
extern __declspec(thread) ModuleState *tls_850;
extern __declspec(thread) char tls_8[];

static __forceinline decltype(tls_850) &State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_850) *)(state + 0x848);
}

Tuple *__fastcall BuildQuestion(tagFUNC *func, Tuple *t, int flag);
int __fastcall MscQuestionToIntrinsic(Tuple *t, int flag, Tuple **out);

static __forceinline bool MscHasBlock(Tuple *t)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1) || t->kind != 0xe || !t->dst)
            continue;
        unsigned char kind = t->dst->kind;
        if (kind != 0xb)
            return true;
    }
    return false;
}

static __forceinline bool MscNotQuestionOpcode(int op)
{
    return op != 0x54d && (op <= 0x5bb || op >= 0x71d || op == 0x627 ||
                          op == 0x63f || op == 0x6ae || op == 0x6af);
}

// @ 0x1004e330 open 84% regalloc: the entry scan keeps its tuple in eax and the operand in ecx (the original the other way round), the opcode range folds into one subtraction, and the thread-block add resolves to this link's TLS offset, not 8
void __fastcall MscBuildQuestion(tagFUNC *func)
{
    int flag = 1;
    if (State_850()->field_398 & 0x1000) {
        if (MscHasBlock(func->field_8->blocks->first))
            flag = 0;
    }
    for (Tuple *t = func->field_8->blocks->first; t; t = t->next) {
        if (t->kind == 0x11) {
            if (t->field_3c) {
                if (t->flags & 8)
                    continue;
                t = BuildQuestion(func, t, flag);
            } else if (!MscNotQuestionOpcode(t->opcode)) {
                if (t->flags & 8)
                    continue;
                t = BuildQuestion(func, t, flag);
            }
        }
        if (t->kind == 0x10)
            MscQuestionToIntrinsic(t, 1, &t);
    }
}
