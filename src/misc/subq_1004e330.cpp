// @ 0x1004e330 open 82%
// MscBuildQuestion: turn eligible conditional branches into OPQUESTION tuples.
// MscBuildQuestion(tagFUNC *) from misc.obj. Same body as the 2005 source
// (MSVC-2005-Decomp/c2/misc.c) with the 2012 tuple kinds and opcode numbers; the
// fast-cap-probe flag is read from the module flags in TLS.
struct Tuple;

struct Module {
    char pad_398[0x398];
    int field_398;
};

struct ThreadState {
    char field_0[0x848];
    Module *mod;                       // TLS + 0x850
};

__declspec(thread) unsigned char tls_0[0x1000];
#define tls_850 (((ThreadState *)&tls_0[8])->mod)

class Tuple {
public:
    void *vtable;                      // 0x00
    Tuple *next;                       // 0x04
    unsigned opcode;                   // 0x08
    unsigned char kind;                // 0x0c
    unsigned char iflags;              // 0x0d
    char field_e[2];
    unsigned type;                     // 0x10
    char field_14[4];
    Tuple *prev;                       // 0x18
    unsigned operandFlags;             // 0x1c
    char field_20[4];
    void *sym;                         // 0x24
    char field_28[8];
    Tuple *src;                        // 0x30
    Tuple *dst;                        // 0x34
    char field_38[4];
    int ccsetters;                     // 0x3c
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                      // 0x1c
};

struct tagGRAPH {
    tagBLOCK *first;                   // 0x00
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                   // 0x08
};

Tuple *__fastcall BuildQuestion(tagFUNC *func, Tuple *t, int flag);
int __fastcall MscQuestionToIntrinsic(Tuple *t, int flag, Tuple **out);

void __fastcall MscBuildQuestion(tagFUNC *f)
{
    Tuple *t;
    int probe = 1;
    ThreadState *state = (ThreadState *)&tls_0[8];
    Module *mod = state->mod;
    if (mod->field_398 & 0x1000) {
        Tuple *u = f->graph->first->first;
        while (u != 0 && ((u->iflags & 1) == 0 || u->kind != 0xe || u->dst == 0 || u->dst->kind == 0xb))
            u = u->next;
        if (u != 0)
            probe = 0;
    }
    for (t = f->graph->first->first; t != 0; t = t->next) {
        if (t->kind == 0x11) {
            unsigned op = t->opcode;
            if ((t->ccsetters != 0 || op == 0x54d ||
                 (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)) &&
                (t->iflags & 8) == 0)
                t = BuildQuestion(f, t, probe);
        }
        if (t->kind == 0x10)
            MscQuestionToIntrinsic(t, 1, &t);
    }
}
