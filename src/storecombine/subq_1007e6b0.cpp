// Whether a tuple is a store the SSA store combiner can handle (storecombine.obj).
// Partial: the type checks and one common path are reconstructed; the opcode jump table is not.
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

extern void *g_103e7370;
extern void *g_103e736c;
extern void *g_103e7368;
extern char g_1007e8b8[];
extern void *g_1007e8a8[];
extern char RegAttrib[];

int EquivType(TupleType *, void *);
int PpSsaIsIntConst(Tuple *, int);
int PpSsaIsMemLeaf(Tuple *, int);

// The type of a leaf is one of the three accepted base classes, or an aggregate within 16 bytes.
static int LeafTypeOk(Tuple *leaf)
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

// @ 0x1007e6b0 open 21%
int __fastcall PpSsaIsCandidateStore(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    switch (t->opcode) {
    case 0x326:
    case 0x327:
    case 0x32a:
    case 0x32b:
    case 0x345:
        break;
    case 0x33c:
        break;
    case 0x33e:
    case 0x342:
        break;
    case 0x343:
    case 0x344:
        return 0;
    default:
        if (t->opcode < 0x13b || t->opcode > 0x15f)
            return 0;
        break;
    }
    if (t->opcode == 0x13b) {
        unsigned cls = (t->type.bits >> 0xc) & 0x1f;
        if (!((1u << cls) & 0x1e))
            return 0;
        if ((t->type.bits & 0xfff) < 8)
            return 0;
    }
    if (!PpSsaIsIntConst(src, 0))
        return 0;
    if (!PpSsaIsMemLeaf(dst, 0))
        return 0;
    return (~(dst->operandFlags >> 8)) & 1;
}
