// build: ltcg
// Warning for a narrowing assignment to a tuple's source (misc.obj): checks the destination and the
// folded constant address, compares the 64-bit value against the source's range and reports the warning.
struct tagSYMBOL;
class Tuple;

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
struct ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct ThreadState {
    char field_0[0xdccc];
    void *field_dccc;
    char field_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;
};

struct tagSYM {
    char field_0[0xc];
    void *field_c;
    char field_10[8];
    Tuple *field_18;
    char field_1c[0xc];
    int field_28;
};

struct tagSymNode {
    char field_0[4];
    void *field_4;
    unsigned char field_8;
    char field_9[0x24 - 9];
    int field_24;
    int field_28;
};

struct tagNode {
    char field_0[0x1c];
    void *field_1c;
    char field_20[0x1b];
    unsigned field_3b;
};

class Tuple {
public:
    int field_0;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    char field_d[3];
    int type;                 // 0x10
    int field_14;
    int field_18;
    int field_1c;
    int line;
    tagSYM *sym;              // 0x24
    int field_28;             // 0x28
    int field_2c;             // 0x2c
    Tuple *src;               // 0x30
    Tuple *dst;               // 0x34
};

int MscFoldConstantAddress(Tuple *t, bool *constant);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int);
void __cdecl warning(unsigned int, int, ...);
extern void *g_100163bc;

// @ 0x10144aa0 open 74% other: 2012-only control flow reconstructed approximately; TLS access order, branch layout and some call shapes differ
void __fastcall MscAssignWarning(Tuple *t, __int64 value)
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    if (tls->field_dcf4 != 0 && FWvmSafe.value == 0)
        return;

    unsigned char kind = t->kind;
    if (kind == 6) {
        if (kind != 3)
            return;
    } else if ((1 << kind) & 6) {
        tagSYM *sym = t->sym;
        tagSymNode *node = (tagSymNode *)sym->field_c;
        int diff = sym->field_28 - node->field_28;
        tagNode *n = (tagNode *)node->field_4;
        if (n == 0)
            return;
        Tuple *p;
        if (node->field_8 == 5) {
            p = t->next;
        } else {
            p = (Tuple *)n->field_1c;
            if (node->field_8 == 4)
                p = (Tuple *)node->field_24;
        }
        if ((n->field_3b & 0x1e0) == 0x40)
            return;
        if ((unsigned)p >= (unsigned)diff) {
            __int64 d = (__int64)(unsigned)p - diff;
            if (d >= value)
                return;
        }
        if (t->field_2c == 0 || t->src != 0 || t->dst == 0 || (((1 << t->dst->kind) & 6) == 0))
            return;
        tagSYM *dsym = t->dst->sym;
        if (dsym->field_18 == 0)
            return;
        bool constant = true;
        int folded = MscFoldConstantAddress(dsym->field_18, &constant);
        if (!constant)
            return;
        if ((unsigned char)folded != 3)
            return;
        void *state = *(void **)((char *)tls + 0xdccc);
        if ((*(unsigned char *)(*(int *)state + 0x20) & 0x40) != 0 && t->next == 0)
            return;
        unsigned short *name;
        if (t->dst->field_0 == 0)
            name = (unsigned short *)g_100163bc;
        else
            name = und_namew((tagSYMBOL *)t->dst, 0);
        warning(1, 0x315, name, p, (int)value, diff);
    } else {
        if ((1 << t->kind) & 6)
            return;
    }
}
