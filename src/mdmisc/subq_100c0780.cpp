// mdmisc: convert machine opcodes to their encodable forms and record each instruction's encoded
// length before branch shortening.
// build: /GS
// @ 0x100c0780 open 67% other: opcode-remap jump table cases guessed (table data not readable), VEX path and frame slots ([ebp-0x4c]/[ebp-0x50]) not reproduced; profile block order 67%

struct tagSYM;
struct tagBLOCK;
struct TupleType { unsigned bits; TupleType() {} TupleType(const TupleType &o) : bits(o.bits) {} };

class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char seqno; int field_24; };   // 0x24
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // 8
    char pad_c[0x68];
    void *frameReg;                 // 0x74
};

struct tagMOD {
    char pad_0[0x364];
    unsigned char field_364;        // 0x364
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);
extern unsigned Vex_Opcodes[];
extern unsigned char g_100c096c[];
extern void *g_100c0954[];

unsigned long __fastcall MapOpcode(unsigned long opcode);
int __fastcall decode(int, Tuple *, unsigned char *, int, int);

static __forceinline tagMOD *Module()
{
    return *(tagMOD **)((char *)__readfsdword(0x2c) + (unsigned)tls_index * 4 + 0x850);
}

void __fastcall MdPrepAdjustBranchLength(tagFUNC *f)
{
    void *saved = f->frameReg;
    unsigned char buf[0x48];

    for (Tuple *t = f->graph->first->first; t; t = t->next) {
        if ((t->flags & 1) == 0) {
            if (t->kind == 0x1a) {
                t->field_24 = 0;
                char subcls = *(signed char *)((char *)t->indirect + 0x35);
                if (subcls == 'T' || subcls == 'U')
                    f->frameReg = (void *)((char *)__readfsdword(0x2c) + (unsigned)tls_index * 4 + 0x113f4 + 0x258);
            }
            continue;
        }
        if (t->kind == 0x11) {
            if (t->src->kind == 4 && *(unsigned char *)((char *)t->src->sym + 0x34) == 3) {
                if (t->opcode == 0xf)
                    t->opcode = 0x1c6;
                else if (t->opcode == 0x10)
                    t->opcode = 0x1c8;
            }
        }
        unsigned op = t->opcode;
        int decoded = 0;
        if (op >= 0x83 && op < 0x141) {
            unsigned savedOp = op;
            int len = decode(0, t, buf, 0, 0);
            if (Module()->field_364 != 0) {
                if ((unsigned)(savedOp - 1) <= 0x4f3)
                    savedOp = Vex_Opcodes[savedOp];
            }
            t->opcode = savedOp;
            t->seqno = (unsigned char)len;
            decoded = 1;
        } else if (op - 0x7e <= 0xc3) {
            switch (op) {
            case 0x83: t->opcode = MapOpcode(0x212); break;
            case 0x84: t->opcode = MapOpcode(op); break;
            case 0xa0: t->opcode = MapOpcode(0x1d4); break;
            case 0xa1: t->opcode = MapOpcode(0x1fd); break;
            case 0xa2: t->opcode = MapOpcode(0x13b); break;
            case 0xa3: t->opcode = MapOpcode(0x13d); break;
            case 0xb0:
                if (t->src->kind == 4 && *(unsigned char *)((char *)t->src->sym + 0x34) == 3) {
                    if (t->opcode == 0xff)
                        t->opcode = MapOpcode(0x100);
                    else if (t->opcode == 0x103)
                        t->opcode = MapOpcode(0x107);
                }
                break;
            }
        }
        if (!decoded) {
            if (t->opcode == 0x1e3)
                t->seqno = 8;
            else
                t->seqno = (unsigned char)decode(0, t, buf, 0, 0);
        }
    }
    f->frameReg = saved;
}
