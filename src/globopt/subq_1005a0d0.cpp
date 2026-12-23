// @ 0x1005a0d0 open 12%
// GoptOptimizeBlock: optimises one block of the global optimiser: it charges the
// block's bit-vector free lists, walks the tuples and rewrites them with
// GoptOptimizeInstr, folding compares and returns when they become constant.

struct tagBLOCK;
struct tagFUNC;
class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[6];
    unsigned long type;             // 0x10
    char field_14[4];
    Tuple *prev;                    // 0x18
    char field_1c[4];
    unsigned short line;            // 0x20
    unsigned short field_22;
    char field_24[0x10];
};
struct tagBLOCK {
    char field_0[8];
    tagBLOCK *next;                 // 0x08
    char field_c[0x10];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x28];
    void *field_4c;                 // 0x4c
    void *field_50;                 // 0x50
    void *field_54;                 // 0x54
    char field_58[0x0c];
    void *field_64;                 // 0x64
    void *field_68;                 // 0x68
};
struct tagFUNC {
    char field_0[0x48];
    int field_48;                   // 0x48
};

struct ThreadState {
    char field_0[0xdcb0];
    int lineBase;                   // 0xdcb0
    int field_dcb4;
    int field_dcb8;
    int lineOffset;                 // 0xdcbc
    char field_dcc0[0xde08 - 0xdcc0];
    void *field_de08;               // 0xde08
    void *field_de0c;               // 0xde0c
    void *field_de10;               // 0xde10
    char field_de14[0xde40 - 0xde14];
    Tuple *field_de40;              // 0xde40
    char field_de44[0xde50 - 0xde44];
    unsigned char field_de50;       // 0xde50
    char field_de51[0xde5d - 0xde51];
    unsigned char field_de5d;       // 0xde5d
    unsigned char field_de5e;       // 0xde5e
};
extern __declspec(thread) ThreadState tls_0;

void __fastcall GoptOptimizeInstr(Tuple *t, tagBLOCK *block, tagFUNC *f);
void __fastcall GoptConstantFoldCompareBlk(tagBLOCK *block, tagFUNC *f, int);
void __fastcall GoptConstantReturnBlk(tagBLOCK *block);
void __fastcall SbvAnd(void *a, void *b);
void __fastcall SbvOr(void *a, void *b);
void __fastcall SbvFreeNode(void *bv, void *node);
void *__fastcall SbvAlloc(void *bv);
char *__fastcall getmem(int pool, unsigned size);

void __fastcall GoptOptimizeBlock(tagBLOCK *block, tagFUNC *f)
{
    if (block->flags & 0x2000000) {
        tls_0.field_de0c = 0;
        return;
    }
    for (tagBLOCK *b = block->next; b; b = b->next) {
        if (block->flags & 0x100000)
            break;
    }
    // Walk the tuples of the block, setting the line globals and optimising each.
    {
        Tuple *t = block->first->next;
        Tuple *end = block->last;
        unsigned char changed = 0;
        while (t != end) {
            tls_0.field_de40 = t->next;
            if (t->flags & 1) {
                tls_0.lineOffset = t->line;
                if (t->line)
                    tls_0.lineBase = t->line + f->field_48;
                if (t->kind == 0xc)
                    changed = 1;
                GoptOptimizeInstr(t, block, f);
                if (block->flags & 0x2000000) {
                    tls_0.field_de50 = 1;
                    return;
                }
            }
            t = tls_0.field_de40;
        }
        if (changed) {
            GoptConstantFoldCompareBlk(block, f, 1);
            if (tls_0.field_de5e)
                GoptConstantReturnBlk(block);
        }
    }
    tls_0.field_de0c = 0;
}

