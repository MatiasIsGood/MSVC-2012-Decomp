// @ 0x10095540 open 23% partial: only the entry checks and the first copy-constructor scan loop were transcribed from the listing (no 2005 reference source exists for this function - it is 2008-only); the main RVO rewrite body, the ctor/dtor symbol walks (MscIsConstructorForRVO, MscDestructorForSym, MscReplaceLeafsForLVO, MscTupleCouldBeInLoop), the FreeList/MakeExcept(0x577) tails and the profiled block layout are not reconstructed; registers and frame (orig sub esp,0x1c) differ
// Return-value optimization: rewrite copy constructions into the caller's return slot (misc.obj).
struct tagSYM;
struct tagFUNC;
class Tuple;

class Tuple {
public:
    void *vtable;            // +0
    Tuple *next;             // +4
    int opcode;              // +8
    unsigned char kind;      // +c
    unsigned char flags;     // +d
    unsigned char field_e;   // +e
    unsigned char condition; // +f
    int f10, f14;            // +10 +14
    Tuple *prev;             // +18
    int f1c, f20;            // +1c +20
    unsigned short f24;      // +24
    unsigned char f25;       // +25
    int f28, f2c, f30, f34, f38, f3c;
};

struct tagFUNC {
    void *symbol;            // +0
    int field_4;             // +4
    void *graph;             // +8
    char pad_c[0xd8];
    int field_e4;            // +e4
    int field_e8;            // +e8
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dcbc;
extern int FWvmSafe;

Tuple *__fastcall FindNext(Tuple *);
int __fastcall EntryHasReturnUDT(Tuple *);
int __fastcall MscIsCopyConstructorForRVO(Tuple *, Tuple *, int *);
int __fastcall MscIsConstructorForRVO(Tuple *, Tuple *);
int __fastcall MscDestructorForSym(Tuple *, Tuple *);
void __fastcall MscReplaceLeafsForLVO(Tuple *, Tuple *, void *);
int __fastcall MscTupleCouldBeInLoop(Tuple *, Tuple *, Tuple *);
void __fastcall Remove(Tuple *);
void __fastcall MoveBefore(Tuple *, Tuple *);
void __fastcall FreeList(Tuple *);
void __fastcall ChangeSDSUtoSDMU(Tuple *);
void __fastcall SduRemoveNoEffect(Tuple *, int);
Tuple *__fastcall MakeExcept(unsigned long, TupleType);
Tuple *__fastcall SymMakeUserVar(void *);
int __fastcall MscTupListFindSym(Tuple *, Tuple *);

void __fastcall MscRVOProcessFunc(tagFUNC *f)
{
    Tuple *t;
    Tuple *copy = 0;
    int found = 0;
    int retType = 0;
    int count = 0;
    int rvo = 0;
    Tuple *first;

    if (tls_dcf4 && !FWvmSafe && f->field_4 != 0)
        f->field_4 = (int)SymMakeUserVar((void *)f->field_4)->f14;
    if (!(((int *)f->symbol)[0x5c / 4] & 0x100000))
        return;
    first = FindNext(((Tuple *)((Tuple *)(*(void **)f->graph))->prev));
    t = first;
    retType = EntryHasReturnUDT(first);
    if (!retType)
        return;
    for (t = ((Tuple *)((Tuple *)(*(void **)f->graph))->prev); t != 0; t = t->next) {
        if (!(t->flags & 1))
            continue;
        t->f24 = 0;
        if (MscIsCopyConstructorForRVO(t, (Tuple *)retType, &rvo)) {
            if (!rvo || copy != 0)
                continue;
            copy = t;
            count++;
            if (count > 1 && (f->field_e4 & 0x1a00000))
                return;
        }
    }
    if (!copy)
        return;
    if (copy->opcode == 0x525 && ((Tuple *)copy->f34)->kind == 6) {
        if (((Tuple *)copy->f34)->f3c > 0)
            return;
    }
    f->field_e8 |= 0x200000;
    tls_dcbc = 0;
}
