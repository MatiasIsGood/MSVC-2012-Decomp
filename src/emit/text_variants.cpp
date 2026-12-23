// build: ltcg /Ob1 /EHs-c-
struct tagSYMBOL;
struct TextVariants {
    tagSYMBOL *dead, *separate, *eh;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x43];
    unsigned alignment;
    char field_47[4];
    unsigned char segmentKind;
    char field_4c[10];
    unsigned field_56;
    tagSYMBOL *pdata;
    union { TextVariants *variants; tagSYMBOL *base; };
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x2e4];
    tagSYMBOL *text;
};
struct ThreadState {
    char pad_b0[0x850 - 0xb0];
    tagMOD *module;             // 850
};
extern __declspec(thread) ThreadState tls_b0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
char *getmem(unsigned, unsigned);
unsigned long newkey();
char *add_sect_completer(tagSYMBOL *, char *);
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *build_PData_seg(tagSYMBOL *, unsigned long, int);
tagSYMBOL *symadd(tagSYMBOL *, int);

// Stand-ins for the rest of the program. The link keeps the stack 8-byte aligned at a call when the callee has doubles and
// every caller above is aligned: that is the original's `push ecx` around the nested add_sect_completer. A function whose
// address is taken aligns the stack itself.
extern double Weight, Total;

__declspec(noinline) char *add_sect_completer(tagSYMBOL *seg, char *suffix)
{
    volatile double total = 0;
    for (char *p = suffix; *p; ++p)
        total += Weight;
    Total = total;
    return getmem((unsigned)seg, (unsigned)suffix);
}

template<bool Separate>
static __forceinline tagSYMBOL *textVariant(tagSYMBOL *base)
{
    tagSYMBOL *seg = 0;
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (PogoMasterFlag.value == 2) {
        if (!base->variants)
            base->variants = (TextVariants *)getmem(4, sizeof(TextVariants));
        else
            seg = Separate ? base->variants->separate : base->variants->dead;
        if (!seg) {
            unsigned long key = base == tls_b0.module->text ? (Separate ? 22 : 25) : newkey();
            seg = newseg(add_sect_completer(base, Separate ? "$zy" : "$zz"),
                         "CODE", key, Separate ? 32 : 27, 0);
            key = base == tls_b0.module->text ? (Separate ? 23 : 26) : newkey();
            seg->pdata = build_PData_seg(seg, key, 1);
            seg->field_56 = base->field_56;
            seg->segmentKind = 0;
            seg->alignment = Separate ? 2 : 16;
            if (Separate)
                seg->base = base;
            seg = symadd(seg, 0);
            if (Separate)
                base->variants->separate = seg;
            else
                base->variants->dead = seg;
        }
    }
    return seg;
}

// @ 0x100f34f0 forced 0,11,12,13/1,2,3,4,5,6,7,8,9,10; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
tagSYMBOL *build_deadtext_segm(tagSYMBOL *base)
{
    return textVariant<false>(base);
}

// @ 0x100f3530 forced 0,11,12,13/1,2,3,4,5,6,7,8,9,10; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; frame align on
tagSYMBOL *build_septext_segm(tagSYMBOL *base)
{
    return textVariant<true>(base);
}

void BuildAll(tagSYMBOL **bases, char *suffix)
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    for (; *bases; ++bases) {
        add_sect_completer(*bases, suffix);
        build_deadtext_segm(*bases);
        build_septext_segm(*bases);
    }
}
extern void (*const BuildAllPointer)(tagSYMBOL **, char *) = BuildAll;
