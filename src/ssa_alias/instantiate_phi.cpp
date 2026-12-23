// Placing a phi for a definition that is only known by its hash value.
class Tuple;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_0 };
enum SSACLASS { SSACLASS_ONE = 1 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    int field_c;                    // 0x0c
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *ud_link;                 // 0x18
    int field_1c[4];                // 0x1c
    tagBLOCK *phiBlock;             // 0x2c

    static Tuple *MakePhi(TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct tagARC {
    tagARC *nextOut;                // 0x00
    tagARC *nextIn;                 // 0x04
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    int field_4;                    // 0x04
    tagARC *incoming;               // 0x08
};

struct tagOPTRENAME {
    int state;                      // 0x00
    tagBLOCK *block;                // 0x04
    Tuple *def;                     // 0x08
    int hash;                       // 0x0c
};

extern const TupleType g_103f3394;  // the type of an int constant
void SsaMarkIndirPhi(Tuple *phi, Tuple *def);
void SsaOptPutPhiInTupleStream(Tuple *phi, tagBLOCK *block, SSACLASS ssaClass);

// @ 0x10112580 exact
void SsaOptInstantiateHshNoPhi(tagBLOCK *block, tagBLOCK *, tagOPTRENAME *rename, SSACLASS ssaClass)
{
    Tuple *def = rename->def;
    Tuple *link = def->ud_link;
    TupleType type = def->type;
    if (link && link->opcode == 0x529)
        type = link->type;
    Tuple *phi = Tuple::MakePhi(type);
    Tuple *hash = Tuple::MakeIntConst(g_103f3394, rename->hash);
    phi->phiBlock = block;
    hash->field_14 = 0;
    hash->ud_link = phi;
    Tuple::AppendDst(phi, hash);
    SsaMarkIndirPhi(phi, def);
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn) {
        Tuple *src = Tuple::Copy(hash, MEMPOOL_0);
        src->field_14 = 0;
        src->ud_link = 0;
        Tuple::AppendSrc(phi, src);
    }
    SsaOptPutPhiInTupleStream(phi, block, ssaClass);
}
