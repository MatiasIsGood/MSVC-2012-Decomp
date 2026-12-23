// @ 0x1005e650 open 71% regalloc: the original is profile-split (the tls-table and RegAttrib checks sit in a cold area) and keeps the entry in edi and tls_index in ebx; ours keeps e in eax, rematerialises "push 4/pop ebx" for the RegAttrib scale and lays the two class loops out differently. Structure (entry search, formals loop, SsaOptPushDefRename call with tls_11488[defno>>2]) follows the 2005 source.
// SsaGoptPushEntry: pushes the entry block's formal parameters (unaliased)
// for the global renamer, ssa_alias.obj.
#pragma warning(disable: 4091)

class Tuple;

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char field_9;                          // +9
    unsigned char field_a;                          // +0xa
    unsigned char field_b;
    void *field_c;                                  // +0xc
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                              // +0x20
    char rest[0x24];
};

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    unsigned type;                                  // +0x10
    int field_14;                                   // +0x14
    Tuple *prev;                                    // +0x18
    void *block;                                    // +0x1c
    unsigned short field_20;                        // +0x20
    unsigned short field_22;                        // +0x22
    unsigned field_24;                              // +0x24
    void *field_28;                                 // +0x28
    unsigned field_2c;                              // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
};

struct tagBLOCK {
    char pad[0x1c];
    Tuple *first;                                   // +0x1c
};
struct tagGRAPH {
    tagBLOCK *first;                                // +0
};
struct tagFUNC {
    char pad[8];
    tagGRAPH *graph;                                // +8
};

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };

extern int tls_index;
extern const unsigned char RegAttrib[];
extern int NoCodeGenPass;
extern __declspec(thread) tagSYM **tls_11488;

struct tagOPTRENAME;
tagOPTRENAME *SsaOptPushDefRename(Tuple *, SSA_CONTEXT, Tuple *, int, tagBLOCK *);

static __forceinline void PushDef(Tuple *entry, Tuple *l, tagBLOCK *b)
{
    l->prev = entry;
    SsaOptPushDefRename(entry, SSA_CONTEXT_ONE, l, (int)tls_11488[((unsigned)l->field_14) >> 2], b);
}

static __forceinline bool LeafIsUnaliased(Tuple *l)
{
    unsigned char k = l->kind;
    if (!((1 << k) & 0x66))
        return false;
    if (k == 1) {
        tagSYM *r = (tagSYM *)l->field_28;
        if (r != 0 && r->kind == 1 && (RegAttrib[r->field_20 * 4] & 4))
            return false;
        return true;
    }
    if (k == 2) {
        tagSYM *o = (tagSYM *)l->field_24;
        if (*(unsigned char *)((char *)o + 0x44) & 4)
            return false;
        if (*(int *)((char *)o->field_c + 0x10) != 0)
            return false;
        if (o->kind == 5) {
            if ((o->field_9 & 2) || (o->field_a & 0x80))
                return false;
            return true;
        }
        return o->kind == 3 || o->kind == 4 || o->kind == 6;
    }
    return k == 3 || k == 4 || k == 6;
}

void __fastcall SsaGoptPushEntry(tagFUNC *f, SSACLASS cls)
{
    tagBLOCK *b = (tagBLOCK *)f->graph->first;
    Tuple *entry = 0;
    for (Tuple *e = b->first; e != 0; e = e->next)
        if (e->kind == 0x17) {
            entry = e;
            break;
        }
    Tuple *l = (Tuple *)entry->field_2c;
    if (cls == SSACLASS_ONE) {
        for (; l != 0; l = l->next)
            if (LeafIsUnaliased(l))
                PushDef(entry, l, b);
    } else if (cls == SSACLASS_THREE) {
        for (; l != 0; l = l->next)
            if (LeafIsUnaliased(l))
                PushDef(entry, l, b);
    }
}
