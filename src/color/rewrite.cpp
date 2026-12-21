// build: ltcg /Ob1
// Rewriting pseudo-registers and split global registers.
struct tagBV;
struct tagCOBLOCKLIST;
enum GLOBREGLASS_ENUM { GLOBREGLASS_I, GLOBREGLASS_F };
struct RegInfo { unsigned long bit; };
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[0xb];
    tagSYM *real;                        // 0x14
    char pad_18[0x20];
    RegInfo *reg;                        // 0x38
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    unsigned type;
    int field_14;                        // 0x14
    Tuple *prev;
    unsigned flags2;
    unsigned short line, field_22;       // 0x20, 0x22
    tagSYM *sym, *reg;
    int field_2c;                        // 0x2c
    Tuple *src, *dst;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
};
struct LoopExit { void *block; LoopExit *next; };
struct tagLOOP {
    char pad[0x24];
    LoopExit *exits;
    char pad_28[0x10];
    tagBV *bv38;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0x88];
    tagLOOP *loop;                       // 0xac
};
struct tagFUNC {
    char pad[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;                   // 0x48
};
// The standalone link maps this state directly to the thread base.
struct RewriteState {
    char pad[0xdcb0];
    unsigned absoluteLine;               // 0xdcb0
    char pad_dcb4[8];
    unsigned line;                       // 0xdcbc
    char pad_dcc0[0x48];
    int field_dd08;                      // 0xdd08
};
__declspec(thread) RewriteState tls;
extern const unsigned short g_1001b2f0[];
void assert(const unsigned short *, int);
unsigned char SbvTestBit(tagBV *, unsigned long);
int HoistOutOfLoop(tagLOOP *, Tuple *, tagSYM *, tagFUNC *);
tagSYM *RegGetSubReg(tagSYM *, int, int);

// The linked Remove discards its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls.line = t->line;
    unsigned short line = t->line;
    if (line)
        tls.absoluteLine = line + func->baseLine;
}

// @ 0x101baf40 open 91% regalloc: the original keeps the block in edi and next in ebx. This build holds the block in ebx and combines the removal calls.
void __fastcall RewriteAsReal(tagFUNC *func)
{
    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        Tuple *next;
        for (Tuple *t = b->first; t != b->last; t = next) {
            next = t->next;
            if (t->flags & 1) {
                if (t->opcode == 0x519) {
                    tagSYM *sym = t->dst->sym;
                    tagLOOP *loop = b->loop;
                    if (loop && sym->reg && !SbvTestBit(loop->bv38, sym->reg->bit) &&
                        (tls.field_dd08 || (loop->exits && !loop->exits->next)) &&
                        !(t->dst->flags2 & 0x2000) && HoistOutOfLoop(loop, t, t->dst->sym, func)) {
                        Tuple::Remove(t, 0);
                        continue;
                    }
                }
                for (int pass = 0; pass < 2; ++pass) {
                    for (Tuple *p = pass == 0 ? t->dst : t->src; p; p = p->next) {
                        if (p->kind == 1 && p->reg->kind == 2) {
                            int size = (unsigned short)p->type & 0xfff;
                            p->reg = RegGetSubReg(p->reg->real, size * 8, 0);
                        }
                    }
                }
                if (t->opcode == 0x518) {
                    SetLine(func, t);
                    assert(g_1001b2f0, 0x78);
                } else if (t->opcode == 0x519) {
                    SetLine(func, t);
                    assert(g_1001b2f0, 0x80);
                } else {
                    continue;
                }
            }
            if (t->kind == 0x1b)
                Tuple::Remove(t, 0);
        }
    }
}

// @ 0x101bb100 open other: rewrites split global registers through a block list with complex per-instruction updates; source shape not yet found
void __fastcall RewriteSplitGlobregs(tagFUNC *func, tagCOBLOCKLIST *block, tagBV *bv)
{
    (void)func; (void)block; (void)bv;
}

// @ 0x101b82a0 open other: corrects dead bits by walking defs and clearing masks across the function; source shape not yet found
void __fastcall CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM cls)
{
    (void)func; (void)cls;
}
