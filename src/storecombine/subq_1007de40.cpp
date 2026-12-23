// build: /O2
// PpSsaCombineStores: SSA store combining over a function's instruction list.
struct tagBV;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;               // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
};

struct InstrNode {
    int field_0;
    Tuple *tuple;                 // 0x04
};
struct InstrList {
    char field_0[0x1c];
    InstrNode *first;             // 0x1c
    Tuple *last;                  // 0x20
};
struct tagFUNCDATA {
    InstrList *field_0;           // 0x00
    InstrList *field_4;           // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFUNCDATA *field_8;          // 0x08
    char field_c[0x3c];
    unsigned field_48;            // 0x48
};

extern void *g_103e7370;
extern void *g_103e736c;
extern void *g_103e7368;
extern char g_1007e0b8[];
extern void *g_1007e0a8[];

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) unsigned short tls_dcbc;

int EquivType(TupleType *, void *);
int PpSsaBlockSIMD(Tuple *, int *);

// The type of a leaf is one of the three accepted base classes, or an aggregate within 16 bytes.
static __forceinline int LeafTypeOk(Tuple *leaf)
{
    TupleType *type = &leaf->type;
    if (EquivType(type, g_103e7370))
        return 1;
    if (EquivType(type, g_103e736c))
        return 1;
    if (EquivType(type, g_103e7368))
        return 1;
    unsigned cls = (type->bits >> 0xc) & 0x1f;
    if (cls == 0xc)
        return (type->bits & 0xfff) <= 0x10;
    if (cls == 0xd)
        return (type->bits & 0xfff) <= 0x10;
    if (cls == 0xe)
        return (type->bits & 0xfff) <= 0x10;
    return 0;
}

static __forceinline int IsStoreOpcode(unsigned op)
{
    switch (op) {
    case 0x326:
    case 0x327:
    case 0x32a:
    case 0x32b:
    case 0x345:
        return 1;
    case 0x33c:
        return 1;
    case 0x33e:
    case 0x342:
        return 1;
    case 0x343:
    case 0x344:
        return 0;
    default:
        return op >= 0x13b && op <= 0x15f;
    }
}

// @ 0x1007de40 open 52% layout: /O2 is the build that matches best and the leaf-type helper is inlined twice as in the original, but the switch's case bodies (jump table g_1007e0a8/g_1007e0b8) are only sketched; then the profile's block order and the and esp,-8 frame
void __fastcall PpSsaCombineStores(tagFUNC *func)
{
    if (tls_1073c == 1)
        return;
    if (tls_dc50 >= 0x7d0)
        return;
    int tries = 0;
    unsigned mask = 0xfff;
    for (;;) {
        int changed = 0;
        Tuple *last = func->field_8->field_4->last;
        for (Tuple *t = func->field_8->field_0->first->tuple; t != last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            tls_dcbc = t->line;
            if (t->line == 0)
                continue;
            tls_dcb0 = t->line + func->field_48;
            if (!IsStoreOpcode(t->opcode))
                continue;
            if (!LeafTypeOk(t->src))
                continue;
            if (!LeafTypeOk(t->dst))
                continue;
            int out = 0;
            if (PpSsaBlockSIMD(t, &out)) {
                changed = 1;
                if (out != 0) {
                    t = (Tuple *)out;
                    continue;
                }
            }
        }
        tries++;
        if (tries >= 4 || !changed)
            return;
    }
    (void)mask;
}
