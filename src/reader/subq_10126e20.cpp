// reader.obj: read one function's procedure body: create its FUNC, set its flags from the
// symbol, build the block/label head, read the tuple stream and clean up. Sections reconstructed
// from this object's listing; the 2005 reference (MSVC-2005-Decomp/c2/reader.c) has the same pass.
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                                 // 0x20
    char field_24[0x38];
    unsigned field_5c;                                 // 0x5c
    unsigned field_60;                                 // 0x60
    unsigned field_64;                                 // 0x64
    unsigned field_68;                                 // 0x68
};
struct tagFUNC {
    tagSYMBOL *symbol;                                 // 0x00
    void *field_4;
    void *field_8;                                     // 0x08
    char field_c[0x0c];
    void *field_18;                                    // 0x18
    char field_1c[0xc8];
    unsigned flags;                                    // 0xe4
    unsigned flags2;                                   // 0xe8
};
struct tagBLOCK {
    char field_0[0xc];
    void *field_c;
    char field_10[0xc];
    Tuple *first;                                      // 0x1c
    Tuple *end;                                        // 0x20
    char field_24[0x94];
    int number;                                        // 0xb8
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd30;
extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) void *tls_7cc;
extern __declspec(thread) void *tls_7fc;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dcac;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcb8;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dc48;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_1073c;
extern int FWvmSafe;
struct tagMOD { char pad_0[0x394]; unsigned flags394; char pad_398[4]; unsigned flags398; };
extern __declspec(thread) tagMOD *tls_850;
int __fastcall is_entrypoint_helper(int);

void *__fastcall getmem(int, unsigned);
void __fastcall freemem(int);
void __fastcall Free(void *);
Tuple *__fastcall newlabel();
void __fastcall ModGetILMap(tagSYMBOL *, int, int, void *);
void __fastcall getsym(void *, tagFUNC *, void *);
void __fastcall RdrGetTuples(void *, tagFUNC *, Tuple *, int, int);
void __fastcall RdrFinalCleanup(tagFUNC *, void *, int);
void __fastcall OptimizeFunction(tagFUNC *);
void __fastcall WpaGenConstGlobInfoUse(tagFUNC *);
int __fastcall SymGetMaxEquivClassCount();
void __fastcall LinResetInfo();

// @ 0x10126e20 open 17% partial: only the entry flag setup, block/label head construction, tuple stream call and cleanup are reconstructed; the 2705-byte hot body is mostly not reproduced
tagFUNC *__fastcall RdrReadProc(tagSYMBOL *sym)
{
    tagFUNC *f;

    if (tls_dd30 != 0) {
        f = (tagFUNC *)getmem(0, 0x10c);
        tls_dcd0 = f;
        f->symbol = sym;
        f->field_18 = getmem(0, 0x1000);
        f->flags &= ~0x200000;
        f->flags |= ((sym->field_5c >> 8) & 1) << 21;
        f->flags &= ~0x800000;
        if (sym->field_5c & 0x200)
            f->flags |= 0x800000;
        f->flags &= ~0x4000000;
        f->flags |= ((sym->field_5c >> 10) & 1) << 26;
        f->flags &= ~0x1000000;
        f->flags |= ((sym->field_5c >> 10) & 1) << 24;
        f->flags &= ~0x8000000;
        if (sym->field_5c & 0x80000)
            f->flags |= 0x8000000;
        f->flags &= ~8;
        if (sym->field_5c & 0x200000)
            f->flags |= 8;
        f->flags &= ~0x20;
        f->flags |= ((tls_850->flags394 >> 8) & 1) << 5;
        if (!FWvmSafe && !(tls_850->flags398 & 4)) {
            f->flags2 &= ~2;
            if (sym->field_5c & 0x8000)
                f->flags2 |= 2;
        }
        if (!(tls_850->flags394 & 0x1000)) {
            tls_dcac = 1;
            tls_dcb0 = 0;
            tls_dcbc = 0;
            LinResetInfo();
            *(int *)((char *)f + 0x48) = 0;
            tls_dcb8 = 0;
        }
        Tuple *first = (Tuple *)getmem(0, 0x34);
        first->flags |= 1;
        first->kind = 0x19;
        first->opcode = 0x591;
        first->line = 0;
        Tuple *second = (Tuple *)getmem(0, 0x34);
        second->flags |= 1;
        second->kind = 0x19;
        second->opcode = 0x591;
        second->line = 0;
        first->next = second;
        second->prev = first;
        Tuple *lab = (Tuple *)getmem(0, 0x40);
        lab->flags |= 1;
        lab->kind = 0x1a;
        lab->opcode = 0x590;
        lab->line = 0;
        *(void **)((char *)lab + 0x2c) = newlabel();
        Tuple *lbl = (Tuple *)getmem(0, 0x40);
        (void)lbl;
        void *table = (void *)getmem(0, 0x34);
        *(int *)((char *)table + 0x10) = 3;
        *(int *)((char *)table + 0x14) = 0xe0;
        *(int *)((char *)table + 0x18) = 0x38;
        f->field_8 = table;
        RdrGetTuples((void *)((char *)f + 0), f, 0, -1, 1);
        tls_dcb0 = 0;
        tls_dcbc = 0;
        if (tls_dcf4 == 0 || FWvmSafe)
            OptimizeFunction(f);
        if (tls_dd30 != 0)
            return f;
        return f;
    }
    return (tagFUNC *)(is_entrypoint_helper(0) ? 1 : 0);
}
