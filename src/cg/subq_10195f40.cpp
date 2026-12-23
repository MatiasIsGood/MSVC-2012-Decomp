// CgRemoveUnreachable: drop the call-graph nodes no path reaches (cg.obj).
// Reconstructed from the disassembly and the older 2005 source (different IR).
struct tagSSR_FUNC {
    char field_0[8];
    void *module;                                   // 0x08
    char field_c[0x14];
    unsigned flags;                                 // 0x20
    char field_24[0x17];
    unsigned field_3b;                              // 0x3b
    unsigned char field_3f;                         // 0x3f
    char field_40[0x1c];
    unsigned field_5c;                              // 0x5c (its word at 0x5d is written too)
};

struct tagCGCALL {
    tagCGCALL *next;                                // 0x00
    unsigned keyOrSym;                              // 0x04
    unsigned short field_8;                         // 0x08
    unsigned char field_a;                          // 0x0a
};

struct tagCGNODE {
    tagCGNODE *next;                                // 0x00
    tagSSR_FUNC *entry;                             // 0x04
    char field_8[0xc];
    tagCGCALL *rawCalls;                            // 0x14
    char field_18[0xe4];
    unsigned char field_fc;                         // 0xfc
};

extern tagCGNODE *CGnodes;
extern int UserProbe_Flag;
extern int BottomOpt;
extern int PogoMasterFlag;
extern int tls_index;
int __fastcall CgPropagateReferenced(tagCGNODE *n);
void *__fastcall symlook(unsigned key, void *module);
int __fastcall InlCanInlineDllImport(tagSSR_FUNC *e);
void __fastcall und_name_aux(tagSSR_FUNC *e, int, int);
void __cdecl PogoPrint(void *out, const char *format, ...);
extern void *g_100276f0;

// @ 0x10195f40 open 57% other: first pass loop is right, the rawCalls pass is only guessed from the 2005 source
void __fastcall CgRemoveUnreachable()
{
    tagCGNODE *n;
    unsigned changed;
    int probe = UserProbe_Flag;

    do {
        changed = 0;
        n = CGnodes;
        if (n == 0)
            break;
        do {
            tagSSR_FUNC *e = n->entry;
            if (probe != 0 && (*(unsigned char *)((char *)e + 0x3f) & 8) != 0)
                e->flags |= 0x2000;
            if ((e->flags & 0x2000) != 0)
                n->field_fc |= 1;
            if ((n->field_fc & 1) != 0)
                changed |= CgPropagateReferenced(n);
            n = n->next;
        } while (n != 0);
        n = CGnodes;
    } while (changed != 0);

    for (; n != 0; n = n->next) {
        tagSSR_FUNC *e = n->entry;
        tagCGCALL *c;
        if ((n->field_fc & 1) != 0)
            continue;
        if (((e->field_3b >> 0xa) & 1) != 0) {
            if (!InlCanInlineDllImport(e))
                continue;
        }
        for (c = n->rawCalls; c != 0; c = c->next) {
            if ((c->field_a & 1) == 0) {
                if (c->keyOrSym != 0 && (*(unsigned char *)((char *)e + 0x34) & 1) == 0) {
                    c->keyOrSym = (unsigned)symlook(c->keyOrSym, e->module);
                    c->field_a |= 1;
                } else {
                    *(unsigned *)((char *)e + 0x5c) &= ~0x20u;
                    *(unsigned short *)((char *)e + 0x5d) -= c->field_8;
                }
            }
        }
    }
}
