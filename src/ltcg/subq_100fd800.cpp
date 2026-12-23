// @ 0x100fd800 open 69% other: rebuilt from the 2005 source (ltcg.c) and the 17.00 listing; the found/new-entry tails are still split differently, TLS offsets are unresolved (0 vs 8) and the profile moved 234 bytes to the cold area
// LtcgMapFile: map (or find already mapped) file by name and cache key; 2005 source ltcg.c has the old shape.
struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;       // 0
    tagFILEMAPLIST *prev;       // 4
    unsigned short *name;       // 8
    unsigned field_c;           // c
    unsigned field_10;          // 10
    void *view;                 // 14
    unsigned size;              // 18
    unsigned id;                // 1c
};
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock>
class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList, FileMapListEnd;
struct WinMdModule {
    char field_0[0x230];
    unsigned field_230;
    char field_234[0x1c];
    unsigned field_250;
    tagFILEMAPLIST *field_254;
};
extern __declspec(thread) WinMdModule *tls_850;
extern unsigned g_103e7fac;
char *__fastcall FMapFile(unsigned short *, unsigned *, unsigned, unsigned);
void __fastcall LtcgCachePolicy(unsigned, int);
void *__fastcall p2malloc(unsigned);
unsigned short *__fastcall p2wcsdup(const unsigned short *);
void __fastcall LtcgPromoteFile(tagFILEMAPLIST *);
void __fastcall LtcgAddToMappedILByteCount(unsigned);

static int NameCmp(const unsigned short *p, const unsigned short *q)
{
    unsigned short c;
    for (;;) {
        c = p[0];
        if (c != q[0])
            break;
        if (!c)
            return 0;
        c = p[1];
        if (c != q[1])
            break;
        p += 2;
        q += 2;
        if (!c)
            return 0;
    }
    return p[0] < q[0] ? -1 : 1;
}

void *__fastcall LtcgMapFile(unsigned short *name, unsigned long a2, unsigned long a3, unsigned int *sizeOut,
                             int pch)
{
    tagFILEMAPLIST *f;
    for (f = FileMapList.ptr; f; f = f->next) {
        if (NameCmp(f->name, name) != 0)
            continue;
        if (a3 != f->field_10 || a2 != f->field_c)
            continue;
        LtcgPromoteFile(f);
        *sizeOut = f->size;
        if (pch == 0)
            tls_850->field_254 = f;
        if (f->view == 0) {
            unsigned sz;
            LtcgCachePolicy(f->size, 1);
            f->view = FMapFile(name, &sz, a2, a3);
            LtcgAddToMappedILByteCount(sz);
            unsigned id = g_103e7fac++;
            f->id ^= id & 0xffffff;
            if (pch == 0)
                tls_850->field_250 = (int)(f->id << 8) >> 8;
            if (pch == 0)
                tls_850->field_230 = (unsigned)f->view;
            return f->view;
        }
        return f->view;
    }
    {
        unsigned sz;
        void *view = FMapFile(name, &sz, a2, a3);
        if (!view)
            return 0;
        LtcgCachePolicy(sz, 0);
        tagFILEMAPLIST *n = (tagFILEMAPLIST *)p2malloc(0x20);
        n->name = p2wcsdup(name);
        n->view = view;
        if (pch == 0) {
            unsigned id = g_103e7fac++;
            n->id ^= id & 0xffffff;
            tls_850->field_250 = (int)(n->id << 8) >> 8;
            tls_850->field_230 = (unsigned)n->view;
        }
        n->field_c = a2;
        n->size = sz;
        n->field_10 = a3;
        n->prev = 0;
        n->next = FileMapList.ptr;
        FileMapList.ptr = n;
        if (n->next)
            n->next->prev = n;
        else
            FileMapListEnd.ptr = n;
        n->id ^= (pch << 24) & 0x1000000;
        *sizeOut = a2;
        LtcgAddToMappedILByteCount(sz);
        if (pch == 0)
            tls_850->field_254 = n;
        return view;
    }
}
