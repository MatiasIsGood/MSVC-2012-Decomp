// Writes one initializer record list (an `initil` chain) into the data symbol's segment, using the
// COFF writer's initrec callback (emit.obj). Partial: the record walk is approximate.
struct tagSEG {
    char field_0[0x18];
    int position;                 // 0x18
    char field_1c[0x30];
    unsigned char field_4c;       // 0x4c
};
struct tagMODULE {
    char field_0[0x2ec];
    tagSEG *codeSeg;              // 0x2ec
    char field_2f0[0x398 - 0x2f0];
    unsigned flags398;            // 0x398
};
struct tagSYMBOL {
    char field_0[0xc];
    tagSEG *seg;                  // 0x0c
    char field_10[0x24];
    unsigned char kind;           // 0x34
    char field_35[6];
    unsigned attributes;          // 0x3b
};
struct initil {
    int kind;                     // 0x00
    initil *next;                 // 0x04
    int field_8;                  // 0x08
    int field_c;                  // 0x0c
    int field_10;                 // 0x10
    tagSYMBOL *sym;               // 0x14
    unsigned flags;               // 0x18
};

extern __declspec(thread) char tls_0[];
extern int FWvmAmbientManaged;
extern int InitialAppDomain;
extern int Nerrors;
extern void (*pob_initrec)(tagSEG *, int);
extern void (*pob_funcptrreloc)(tagSEG *, ...);
extern void (*pob_tokenfuncptrreloc)(tagSEG *, ...);
extern char g_10016688[];

tagSYMBOL *symlook(unsigned, tagMODULE *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
tagSYMBOL *EmitGetSsrFromKey(unsigned);
void assert(char *, unsigned);

// @ 0x1011ee10 open 40%
void __fastcall obj_initializer(initil *init)
{
    tagMODULE *module = *(tagMODULE **)(tls_0 + 0x850);
    tagSYMBOL *sym = init->sym;
    int isBss = 0;
    unsigned oldPos;
    initil *it;
    int kind;

    if (sym == 0) {
        sym = symlook(init->field_10, module);
        if (sym == 0)
            return;
    }
    if ((sym->kind == 4 || sym->kind == 1) && (sym->attributes & 0x400))
        sym = get_nonimport(sym);

    kind = init->kind;
    tagSEG *seg;
    if (kind == 0) {
        seg = sym->seg;
    } else if (kind == 0xa) {
        seg = module->codeSeg;
    } else if (kind == 0x19) {
        isBss = 1;
        seg = sym->seg;
    } else {
        assert(g_10016688, 0x2ac);
        seg = 0;
    }
    oldPos = seg ? seg->position : 0;
    for (it = init;; it = it->next) {
        kind = it->kind;
        if (kind == 0 || kind == 0x19) {
            if (seg)
                seg->position = it->field_c + sym->seg->position;
        } else if (kind != 0xa) {
            if (sym && sym->seg)
                *(tagMODULE **)(tls_0 + 0x850) = 0;
            if (seg) {
                if (isBss == 0 && 0)
                    ;
                else
                    seg->position += ((int (*)(tagSEG *, int))pob_initrec)(seg, isBss);
            }
            *(tagMODULE **)(tls_0 + 0x850) = module;
        }
        if (it->next == 0)
            break;
    }
    if (seg && seg->field_4c != 0x14)
        seg->position = oldPos;
    init->flags |= 1;
}
