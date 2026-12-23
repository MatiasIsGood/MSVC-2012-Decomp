// @ 0x10115060 open 53% other: no 2005 reference; the tuple/type-class walk and the init-record field meanings are only structurally reconstructed from the listing, and the two symbol-emission blocks are approximated. Control flow of the original (strided arrays, 0x14-byte state table) is partly recovered.
// rgnmd.obj: emit the IP-to-state map of a function into the C++ function-info record.
#include "tuple.h"

struct tagREGION;
struct tagSYMBOL;

struct tagSYMBOL {
    int field_0;              // 0x00
    char *name;               // 0x04
};

struct initil {
    void *field_0;            // 0x00
    initil *next;             // 0x04
    int field_8;              // 0x08
    unsigned short field_c;   // 0x0c
    int field_e;              // 0x0e
    int field_10;             // 0x10
    int field_12;             // 0x12
    char field_16[4];
    int field_1a;             // 0x1a
};

struct tagFUNCLOC {
    char pad_0[8];
    __int64 field_8;          // +8
};

struct tagFUNC {
    tagSYMBOL *symbol;        // 0x00
    char field_4[0x24];
    void *field_28;           // 0x28
    void *field_2c;           // 0x2c
    Tuple *src;               // 0x30
    char field_34[2];
    unsigned char field_36;   // 0x36
};

extern unsigned char DeferSymbolEmission;
extern void *Symtab0;
extern char g_1001b44c[];
extern __declspec(thread) char tls_0[];   // the thread block

char *getmem(unsigned, unsigned);
template <int N, class T> T *__fastcall AllocateArray(unsigned);
void *__fastcall newnametabwithname(int, void *, int, int, int, int, int, int, int, int, int);
void __fastcall AssociateInitSymbol(void *);
void __fastcall RgnMdMakeSymName(void *, const char *, const char *, int);
void __fastcall SsrChangeAlignment(void *, int);
initil *__fastcall new_init(int);
void __fastcall put_init(initil *, tagREGION *);
void __fastcall to_be_emitted(tagREGION *, int);
void __fastcall putsym(void *, int, tagREGION *);
initil **__fastcall InitCreateSymbolicSubrec(initil **, void *, int, int, int);
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *);
void __fastcall RgnMdEmitSepCodeIpToStateMap(Tuple *, Tuple *, int *, initil ***, int *);

// Emits one symbolic subrecord per function-location change of the instruction
// stream, then the init symbols of the map.
void __fastcall RgnMdEmitIpToStateMap(initil ***rec, tagFUNC *func)
{
    initil *init = new_init(0);
    initil **cur = &init->next;
    int n = 0;
    Tuple **tab1 = AllocateArray<8, Tuple *>(0xff);
    Tuple **tab2 = AllocateArray<8, Tuple *>(0xff);
    tab2[0] = 0;
    tab1[0] = 0;
    Tuple *t = func->src;
    int count = 0;
    int state = -2;
    char *th = tls_0;
    int savedDccc = *(int *)(th + 0xdccc);
    *(int *)(th + 0xdccc) = (int)func;
    if (*(int *)((char *)func->field_2c + 4) == 7) {
        for (t = t->next; t && *(int *)(th + 0x123f4) == 0; t = t->next) {
            int cls = *(int *)((char *)*(void **)t + 4);
            if (cls != 7 && cls != 8 && cls != 5 && cls != 6)
                break;
            for (Tuple *u = *(Tuple **)((char *)*(void **)((char *)func + 8) + 0x1c); u; u = u->next) {
                if (!(u->flags & 1))
                    continue;
                int idx = u->field_2c;
                int v;
                if (idx == -1)
                    v = -1;
                else
                    v = *(int *)(th + 0x119f0 + idx * 0x14 + 8);
                if (v == state || v == -2)
                    continue;
                state = v;
                tagFUNCLOC *loc = UWGetFuncLoc(u);
                int off = (int)loc->field_8 - *(unsigned char *)((char *)u + 0x24);
                initil **sub = InitCreateSymbolicSubrec(cur, *(void **)((char *)tab2 - 4 + n * 4), off, 4, 0x12);
                initil *ni = new_init(1);
                *sub = ni;
                ni->field_1a = 1;
                ni->field_c = 4;
                ni->field_8 = 2;
                ni->field_e = v;
                ni->field_12 = v < 0 ? -1 : 0;
                cur = &ni->next;
                count++;
            }
        }
    }
    *(int *)(th + 0xdccc) = savedDccc;
    int align = DeferSymbolEmission ? 4 : 0;
    void *nameTab = newnametabwithname(0, Symtab0, 6, n << 3, 4, align, 4, 0x80, 0, 0, 0);
    RgnMdMakeSymName(nameTab, g_1001b44c, func->symbol->name, 0);
    *(int *)((char *)nameTab + 0xc) = *(int *)((char *)*(int *)(th + 0xdcd0) + 0x56);
    AssociateInitSymbol(nameTab);
    SsrChangeAlignment(nameTab, 1);
    init->field_10 = *(int *)((char *)nameTab + 0x28);
    put_init(init, (tagREGION *)func);
    if (DeferSymbolEmission)
        putsym(Symtab0, 2, (tagREGION *)nameTab);
    initil *r = new_init(1);
    initil **out = (initil **)rec;
    (*out)->next = r;
    r->field_1a = 1;
    r->field_c = 4;
    r->field_8 = 2;
    r->field_e = state;
    r->field_12 = state < 0 ? -1 : 0;
    initil *r2 = new_init(1);
    r->next = r2;
    r2->field_1a = 1;
    r2->field_c = 4;
    r2->field_8 = 2;
    r2->field_e = 0;
    r2->field_12 = 0;
    initil **res = InitCreateSymbolicSubrec(&r2->next, nameTab, 0x12, 0, 0);
    *rec = res;
    to_be_emitted((tagREGION *)func, (func->field_36 >> 5) & 1);
}
