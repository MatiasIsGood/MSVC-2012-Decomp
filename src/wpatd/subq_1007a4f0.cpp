// @ 0x1007a4f0 open 8%
// Collects memory-reference alignment info of an instruction's operands (wpatd.obj).
struct tagSYM;
class Tuple;

class Tuple {
public:
    void *vtable;             // +0
    Tuple *next;              // +4
    int opcode;               // +8
    unsigned char kind;       // +c
    unsigned char flags;      // +d
    unsigned char field_e;    // +e
    unsigned char condition;  // +f
    int f10, f14;             // +10 +14
    Tuple *prev;              // +18
    int f1c, f20;             // +1c +20
    int f24;                  // +24
    int f28;                  // +28
    int f2c;                  // +2c
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) char tls_0[];
extern unsigned char g_1007a8e0[];
extern void *g_1007a8bc[];
extern unsigned char RegAttrib[];

int __fastcall WpaTDLeafIsSymWithMemRefAlignInfo(Tuple *, void *);
int __fastcall WpaTDLeafIsConstWithMemRefAlignInfo(Tuple *, void *);
int __fastcall WpaTDLeafHasMemRefAlignInfoExtended(Tuple *, void *);
int __fastcall WpaTDLeafIsConst(Tuple *, void *);

int __fastcall WpaTDCollectMemRefAlignInfoInstr(Tuple *t)
{
    int lo = 0;                 // +0x18
    int hi = 0;                 // +0x14
    int changed = 0;
    Tuple *op;
    int idx;

    if (tls_123f4 != 0) {
        char *m = *(char **)(tls_0 + 0x850);
        if (m != 0 && (*(unsigned char *)(m + 0x398) & 1))
            return 0;
    }
    op = t->dst;
    if (op == 0)
        return changed;
    {
        unsigned char k = op->kind;
        if (!((1 << k) & 0x66))
            return changed;
        if (k == 1) {
            Tuple *s = (Tuple *)op->f28;
            if (s != 0 && s->opcode == 1) {
                unsigned r = (unsigned)s->f20;
                if (RegAttrib[r * 4] & 4)
                    return 1;
            }
        }
        idx = op->f14 >> 2;
        if (idx == 0)
            return changed;
        if ((unsigned)(t->opcode - 0x50d) > 0x2a)
            return changed;
        switch (g_1007a8e0[t->opcode - 0x50d]) {
        default:
            break;
        }
    }
    return changed;
}
