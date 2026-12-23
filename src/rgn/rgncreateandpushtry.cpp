// Starts a try region at a tuple and makes it the current region.
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    union { TupleType type; Tuple *branch; };
    union { int field_14; Tuple *lastRef; };
    Tuple *prev;
    union { tagBLOCK *block; tagREGION *region; Tuple *instr; };
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
enum REGIONKIND { REGION_TRY = 3 };
struct tagTRYINFO {
    int field_0;
    int field_4;
};
struct tagREGION {
    char field_0[0x20];
    tagTRYINFO *info;
    int tryKind;
};
struct TLSSTATE {
    char field_0[0x113f8];
    tagREGION *root;
    tagREGION *current;
};
extern __declspec(thread) TLSSTATE tls_0;
tagREGION *RgnMakeRegion(REGIONKIND, Tuple *, int, tagREGION *);
// @ 0x101a7c60 forced 0,2,6,7,3,4,1,5; frame align pad
void RgnCreateAndPushTry(int number, Tuple *t)
{
    tls_0.current = RgnMakeRegion(REGION_TRY, t, number, tls_0.current);
    if (!tls_0.root)
        tls_0.root = tls_0.current;
    if (t->opcode == 0x56d) {
        tls_0.current->info = (tagTRYINFO *)t->field_3c;
        if (((tagTRYINFO *)t->field_3c)->field_4 == 1)
            tls_0.current->tryKind = 1;
        else
            tls_0.current->tryKind = 0;
    } else {
        tls_0.current->tryKind = 2;
    }
}
