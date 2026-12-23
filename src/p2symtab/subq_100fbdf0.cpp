// @ 0x100fbdf0 open 84%
// p2symtab.obj: ProcessSegmentInits - write the segment initializers of the current module
// and retire their records. The 2005 compiler has the same function (p2symtab.c); the 2012
// code is rewritten, so the structure here follows the disassembly. Module is TLS+0x850.
#include "pool.h"

struct tagSYMBOL;

struct initil {
    int kind;                     // 0x00
    initil *child;                // 0x04
    initil *next;                 // 0x08
    int field_c;                  // 0x0c
    unsigned long value;          // 0x10
    tagSYMBOL *sym;               // 0x14
    int flags;                    // 0x18
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    initil *field_37;             // 0x37
};
#pragma pack(pop)

extern __declspec(thread) char tls_0[];
#define Module (*(struct tagMOD **)(tls_0 + 0x850))

struct tagMOD {
    char field_0[0x10];
    initil *initlist;             // 0x10
    void *field_14;               // 0x14
    char field_18[0x10];
    initil *field_28;             // 0x28
};

extern char *Obj_name;

void __fastcall free_init(initil *);
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
initil *__fastcall find_initil(unsigned long key, tagMOD *mod);
void __fastcall CoffWriteSegmentInit(tagSYMBOL *seg, unsigned short *data, unsigned long len);

void __fastcall ProcessSegmentInits()
{
    initil *n = Module->field_28;
    if (n != 0) {
        tagSYMBOL *seg = symlook(n->value, Module);
        initil *it;
        for (initil *c = n->child; c != 0; c = c->child) {
            tagSYMBOL *sym = symlook((unsigned long)c->next, Module);
            if (sym)
                it = sym->field_37;
            else
                it = find_initil((unsigned long)c->next, Module);
            if (Obj_name != 0)
                CoffWriteSegmentInit(seg, (unsigned short *)it->next, it->field_c);
        }
        free_init(Module->field_28);
        tagSYMBOL *s2 = symlook(it->value, Module);
        it->flags |= 1;
        it->sym = s2;
        n = n->next;
    }
    Module->field_28 = n;

    n = Module->initlist;
    while (n != 0) {
        initil *next = n->next;
        free_init(n);
        n = next;
    }
    Module->initlist = 0;
    Module->field_14 = 0;
}
