// @ 0x100c0280 open 10% partial: only the tuple scan (kind 0x19, opcodes 0x53d/0x58d, flags bit 0) and the call to GdfInsertAssertion are written; the SymTuple/OpTuple construction with HshEnterAssertion, the TLS pools at 0x7ac/0x7fc and the interface-check arms are not reconstructed
// GdfInsertAssertions: inserts the interface-cast assertions of a function as
// hash assertions in the global data-flow graph (globdf.obj). The body walks
// the tuples, skips non-candidates, and builds a SymTuple/OpTuple pair for each
// interface cast, entering it with HshEnterAssertion.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned short bits;            // 0x10
    char field_12[2];
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    int field_24;
    union { int field_28; void *sym; };
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[4];
    char field_8[0x14];
    Tuple *first;                   // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0x3c];
    unsigned field_48;              // 0x48
};

void __fastcall GdfInsertAssertion(Tuple *, Tuple *);

void __fastcall GdfInsertAssertions(tagFUNC *func)
{
    Tuple *field = 0;

    for (Tuple *t = func->graph->first->first; t != 0; t = t->next) {
        if (t->kind == 0x19) {
            field = (Tuple *)t->field_28;
            continue;
        }
        if (t->opcode == 0x53d || t->opcode == 0x58d)
            continue;
        if (!(t->flags & 1))
            continue;
        // The cast assertion itself (interface check, then the SymTuple/OpTuple
        // pair with HshEnterAssertion): not reconstructed.
        GdfInsertAssertion(t, field);
    }
}
