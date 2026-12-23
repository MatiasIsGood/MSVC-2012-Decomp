// @ 0x1004e330 open 84%
// Turn eligible conditional branches into question tuples.

struct tagBLOCK;
struct tagMOD;

class Tuple {
public:
    void *field_0;                  // +0
    Tuple *next;                    // +4
    int opcode;                     // +8
    unsigned char kind;             // +0xc
    unsigned char iflags;           // +0xd
    char field_e[0x22];             // +0xe
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    char field_38[4];               // +0x38
    int field_3c;                   // +0x3c
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // +0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // +0
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // +8
};
struct tagMOD {
    char field_0[0x398];
    unsigned field_398;             // +0x398
};
// The thread's state at TLS offset 8 (docs/codegen.md, Thread-local state).
struct InlineState {
    char field_0[0x848];
    tagMOD *field_848;              // +0x848: the current module (TLS 0x850)
};
extern __declspec(thread) InlineState tls_8;

Tuple *__fastcall BuildQuestion(tagFUNC *, Tuple *, int);
void __fastcall MscQuestionToIntrinsic(Tuple *, int, Tuple **);

void __fastcall MscBuildQuestion(tagFUNC *f)
{
    int probe = 1;
    tagMOD *mod = tls_8.field_848;
    if (mod->field_398 & 0x1000) {
        Tuple *s = f->graph->first->first;
        while (s != 0 && ((s->iflags & 1) == 0 || s->kind != 0xe || s->dst == 0 || s->dst->kind == 0xb))
            s = s->next;
        if (s != 0)
            probe = 0;
    }
    for (Tuple *t = f->graph->first->first; t != 0; t = t->next) {
        if (t->kind == 0x11) {
            if (t->field_3c != 0 || t->opcode == 0x54d ||
                (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f &&
                 t->opcode != 0x6ae && t->opcode != 0x6af)) {
                if (t->iflags & 8)
                    continue;
                t = BuildQuestion(f, t, probe);
            }
        }
        if (t->kind == 0x10)
            MscQuestionToIntrinsic(t, 1, &t);
    }
}
