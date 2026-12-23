// @ 0x100ebec0 open 9%
struct tagCALLSIGNATURE;

class Tuple;

struct RefTISlot {
    unsigned long type;   // +0
    int count;            // +4
};

extern void *RefTIHashTabFunc;
extern unsigned long g_103f3880;
extern void EnterCallSignature(void *table, tagCALLSIGNATURE *sig, unsigned char kind);

class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;   // +0xc
    unsigned char flags;  // +0xd
    char pad_e[2];
    unsigned field_10;    // +0x10
    char pad_14[8];
    char *field_1c;       // +0x1c
    char pad_20[4];
    void *field_24;       // +0x24
    char pad_28[8];
    Tuple *src;           // +0x30
    Tuple *dst;           // +0x34
    int field_38;         // +0x38
    char pad_3c[1];
    unsigned char field_3d; // +0x3d

    static tagCALLSIGNATURE *GetCallSignature(Tuple *t);
};

tagCALLSIGNATURE *Tuple::GetCallSignature(Tuple *t)
{
    RefTISlot table[0x401];
    int count = 0;
    unsigned long type;

    for (int i = 0; i < 0x401; i++) {
        table[i].type = 0;
        table[i].count = 0;
    }

    if (t->kind == 0xe) {
        Tuple *s = t->src;
        Tuple *d = t->dst;
        for (Tuple *p = (Tuple *)((Tuple *)s)->field_1c; p; p = (Tuple *)p->field_1c) {
            if (p->kind == 1 && !(p->flags & 0x80) && count < 0x401) {
                type = p->field_10;
                table[count].type = type;
                table[count].count = p->field_38;
                count++;
            }
        }
        (void)d;
    } else {
        type = t->field_10;
        table[0].type = type;
        count = 1;
    }
    tagCALLSIGNATURE *sig = 0;
    EnterCallSignature(table, sig, 0);
    return sig;
}
