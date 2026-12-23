// @ 0x1011e760 open 56% regalloc: the record dispatch (0/0x15 vs 10 vs 0x13 vs 9/0xc) and the LTCG symbol lookup paths are reconstructed approximately; frame is 8-aligned in the original (and esp, -8)
#include <string.h>
// process_initil (p2symtab.obj): reads the records of the initializer stream: 0/0x15 = an initializer
// (key, size, value nodes) -> put_init, 10 = a code initializer -> obj_initializer, 0x13 = switch to another
// stream, 9/0xc skipped, 0xf/-1 = end. 2005: MSVC-2005-Decomp/c2/p2symtab.c:2629.

struct tagSYM;
struct tagINITIL;
struct tagMOD {
    char field_0[0x14];
    tagINITIL *field_14;                            // 0x14
};

struct tagILMAP {
    unsigned char *cur;                             // 0x00
    unsigned char *base;                            // 0x04
    unsigned long aux;                              // 0x08
};

struct tagINITIL {
    int type;                                       // 0x00
    tagINITIL *next;                                // 0x04
    int field_8;
    int size;                                       // 0x0c
    int key;                                        // 0x10
};

struct TlsState {
    char field_0[0x444];
    tagINITIL *freeInit;                            // 0x444
    char field_448[0x408];
    tagMOD *module;                                 // 0x850
    char field_854[0xdcf0 - 0x854];
    void *field_dd24;                               // 0xdd24
    char field_dd28[0x19dc];
    void *field_f704;                               // 0xf704
};
extern __declspec(thread) TlsState tls_0;
extern int Ltcg;

int keyread(tagILMAP *m);
void *getmem(int pool, int size);
void init_values(tagILMAP *m, tagINITIL *i);
tagSYM *symlookglobal(tagMOD *module, int key);
tagSYM *symlooklocal(void *tab, int key);
void put_init(tagINITIL *i);
int loread(tagILMAP *m);
void tiskip(tagILMAP *m);
tagINITIL *new_init(int type);
void obj_initializer(tagINITIL *i);
void free_init(tagINITIL *i);
tagILMAP *ModGetPchData(tagMOD *module);
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);
extern const unsigned short g_10018870[];

static __forceinline tagINITIL *AllocInit(int rec)
{
    tagINITIL *i;
    if (tls_0.freeInit != 0) {
        i = tls_0.freeInit;
        tls_0.freeInit = i->next;
        memset(i, 0, 0x1e);
    } else {
        i = (tagINITIL *)getmem(0x1f, 0x1e);
    }
    i->type = rec;
    return i;
}

void __fastcall process_initil(tagILMAP *m)
{
    for (;;) {
        int rec;
        tagINITIL *i;
        if (!(m->base + m->aux > m->cur))
            return;
        rec = *(signed char *)m->cur;
        m->cur++;
        switch (rec) {
        case 0: {
            int key = keyread(m);
            i = AllocInit(rec);
            i->key = key;
            signed char c = *(signed char *)m->cur++;
            if (c == -0x80) {
                i->size = *(int *)m->cur;
                m->cur += 4;
            } else {
                i->size = c;
            }
            init_values(m, i);
            tagMOD *module = tls_0.module;
            tagSYM *sym = symlookglobal(module, key);
            if (sym != 0) {
                if (Ltcg == 0) {
                    put_init(i);
                } else {
                    if (tls_0.field_dd24 != 0 && *(int *)((char *)tls_0.field_dd24 + 8) == (int)(size_t)i)
                        put_init(i);
                    else if (tls_0.field_f704 != 0 && symlooklocal(tls_0.field_f704, key) != 0)
                        put_init(i);
                    else if (module->field_14 == 0)
                        module->field_14 = i;
                    else {
                        module->field_14->next = i;
                        module->field_14 = i;
                    }
                }
            } else if (Ltcg != 0) {
                if (tls_0.field_dd24 != 0 && *(int *)((char *)tls_0.field_dd24 + 8) == (int)(size_t)i)
                    put_init(i);
                else if (tls_0.field_f704 != 0 && symlooklocal(tls_0.field_f704, key) != 0)
                    put_init(i);
                else if (module->field_14 == 0)
                    module->field_14 = i;
                else {
                    module->field_14->next = i;
                    module->field_14 = i;
                }
            }
            break;
        }
        case 9:
            keyread(m);
            break;
        case 10:
            i = new_init(10);
            i->key = 0;
            i->size = loread(m);
            init_values(m, i);
            obj_initializer(i);
            free_init(i);
            break;
        case 0xc:
            m->cur++;
            break;
        case 0x13: {
            int off = loread(m);
            tagILMAP *pch = ModGetPchData(tls_0.module);
            pch->cur = pch->base + off;
            m = pch;
            break;
        }
        case 0x15: {
            int off = loread(m);
            tagILMAP *pch = ModGetPchData(tls_0.module);
            pch->cur = pch->base + off;
            break;
        }
        case -1:
        case 0xf:
            return;
        default:
            assert(g_10018870, 0x195a);
        }
    }
}

