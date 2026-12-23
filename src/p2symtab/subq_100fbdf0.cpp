// p2symtab.obj: process the module's segment initializer records.
struct INITIL {
    char field_0[4];
    INITIL *child;          // 0x04 also the next of a child record
    INITIL *next;           // 0x08
    char field_c[4];
    unsigned long key;      // 0x10
    void *sym;              // 0x14
    unsigned long flags;    // 0x18
};
struct tagMODULE {
    char field_0[8];
    INITIL *field_8;        // 0x08
    char field_c[4];
    INITIL *field_10;       // 0x10
    INITIL *field_14;       // 0x14
    char field_18[0x10];
    INITIL *field_28;       // 0x28
};
struct ThreadState {
    char pad[0x850];
    tagMODULE *module;      // tls_850
};
extern __declspec(thread) ThreadState tls_0;
extern int Obj_name;
struct SSR;
SSR *__fastcall symlook(unsigned long key, tagMODULE *mod);
INITIL *__fastcall find_initil(unsigned long key, tagMODULE *mod);
void __fastcall free_init(INITIL *);
void __fastcall CoffWriteSegmentInit(SSR *seg, unsigned short len, unsigned long data);

// @ 0x100fbdf0 open 67%
void __fastcall ProcessSegmentInits()
{
    tagMODULE *module = tls_0.module;
    INITIL *n = module->field_28;
    while (n != 0) {
        INITIL *next = n->next;
        SSR *seg = symlook(n->key, module);
        INITIL *it = 0;
        for (INITIL *c = n->child; c != 0; c = c->child) {
            it = find_initil((unsigned long)c->next, module);
            if (Obj_name != 0) {
                INITIL *leaf = it->child;
                CoffWriteSegmentInit(seg, *(unsigned short *)((char *)leaf + 0xc),
                                     *(unsigned long *)((char *)leaf + 0xe));
            }
        }
        free_init(module->field_28);
        SSR *s2 = symlook(it->key, module);
        it->flags |= 1;
        it->sym = s2;
        module->field_28 = next;
        n = next;
    }
    for (INITIL *p = module->field_10; p != 0; ) {
        INITIL *next = p->next;
        free_init(p);
        p = next;
    }
    module->field_10 = 0;
    module->field_14 = 0;
}
