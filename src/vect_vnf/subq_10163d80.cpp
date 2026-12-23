// @ 0x10163d80 open 11% other: only the opening VNF_UnrollLoop/FindNextOpcode sequence and the first Copy calls are reproduced; the vectoriser's tuple-building body (MakeBinary/MakeUnary/MakeBranch, block relinking and the STL iterator code) is not
// VNF_TransformToTuple: turns the vectoriser's candidate loop into tuples.
struct tagSYM;
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0xa];
    Tuple *prev;                    // 0x18
    int field_1c;
    int line;                       // 0x20
    unsigned short field_24_w;
    unsigned short field_26_w;
    tagSYM *sym;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagFUNC;
struct tagSYM;
struct VNFInfo {
    char field_0[0x1c];
    Tuple *field_1c;            // 0x1c
    int field_20;               // 0x20
    char field_24[0x10];
    void *field_34;             // 0x34
    unsigned char field_38;     // 0x38
    unsigned char field_39;     // 0x39
    unsigned char field_3a;     // 0x3a
    char field_3b;
    Tuple *field_3c;            // 0x3c
    Tuple *field_40;            // 0x40
    char field_44[0x10];
    Tuple *field_54;            // 0x54
    Tuple *field_58;            // 0x58
    Tuple *field_5c;            // 0x5c
    char field_60[0xc];
    Tuple *field_6c;            // 0x6c
    char field_70[4];
    Tuple *field_74;            // 0x74
    Tuple *field_78;            // 0x78
    Tuple *field_7c;            // 0x7c
    Tuple *field_80;            // 0x80
    Tuple *field_84;            // 0x84
    Tuple *field_88;            // 0x88
    Tuple *field_8c;            // 0x8c
    Tuple *field_90;            // 0x90
    Tuple *field_94;            // 0x94
    Tuple *field_98;            // 0x98
    int field_9c;               // 0x9c
    char field_a0[0x11];
    unsigned char field_b1;     // 0xb1
    char field_b2[0xa];
    Tuple *field_bc;            // 0xbc
    char field_c0[0x1c];
    int field_dc;               // 0xdc
};
struct tagFUNC {
    char field_0[0x18];
    void *field_18;             // 0x18
    char field_1c[0x18];
    unsigned field_34;          // 0x34
};

void __fastcall VNF_UnrollLoop(Tuple *t);
Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned long opcode);
Tuple *__fastcall Copy(Tuple *t, int flag);

Tuple *__fastcall VNF_TransformToTuple(tagFUNC *func, Tuple *t)
{
    VNFInfo *info = (VNFInfo *)t->prev;
    if (info->field_b1 == 0 && info->field_dc != 0)
        return t;
    VNF_UnrollLoop(t);
    Tuple *found = FindNextOpcode(t, 0x591);
    Tuple *first = info->field_1c;
    int limit = info->field_20;
    Tuple *dst = (Tuple *)func->field_34;
    Tuple *result = 0;
    Tuple *unrolled = 0;
    if (dst)
        return (Tuple *)info;
    if (info->field_44 != 0)
        return (Tuple *)info;
    Tuple *saved = info->field_80;
    if (info->field_84 != 0)
        unrolled = Copy(info->field_84, 0);
    if (info->field_38 != 0 && info->field_88 != 0)
        result = Copy(info->field_88, 0);
    Tuple *t90 = Copy(info->field_90, 0);
    int t9c = info->field_9c;
    Tuple *t94 = 0;
    Tuple *t98 = 0;
    if (t9c != 0) {
        t94 = Copy(info->field_94, 0);
        t98 = Copy(info->field_98, 0);
    }
    if (unrolled == 0)
        unrolled = Copy(info->field_8c, 0);
    (void)found;
    (void)first;
    (void)limit;
    (void)saved;
    (void)t90;
    (void)t94;
    (void)t98;
    return result;
}
