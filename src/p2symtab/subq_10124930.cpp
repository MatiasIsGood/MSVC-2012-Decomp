// p2symtab.obj: reads one symbol record from the IL stream and builds the symbol for it.
// Ported from the 2005 compiler's readsym (p2symtab.c) onto the 17.00 layout.
struct tagILMAP {
    char *cursor;               // 0
    char read() {
        char ch = *cursor;
        ++cursor;
        return ch;
    }
};
struct MODULE;
struct tagSYMBOL;
struct TUPLE;
struct CGNODE;
struct CORSIG;

#define SSR_COMMON                                                                     \
    struct tagSYMBOL *hashNext;       /* 0x00 */                                              \
    char *name;                 /* 0x04 */                                              \
    struct MODULE *module;      /* 0x08 */                                              \
    struct tagSYMBOL *seg;            /* 0x0c */                                              \
    struct TUPLE *sym;          /* 0x10 */                                              \
    void *f14;                  /* 0x14 */                                              \
    int offset;                 /* 0x18 */                                              \
    int size;                   /* 0x1c */                                              \
    unsigned flags;             /* 0x20 */                                              \
    unsigned char f24[4];       /* 0x24 */                                              \
    unsigned key;               /* 0x28 */                                              \
    int feType;                 /* 0x2c */                                              \
    unsigned char cls;          /* 0x30 */                                              \
    char subcls;                /* 0x31 */                                              \
    unsigned char fl32;         /* 0x32 */

#pragma pack(push, 1)
typedef struct tagSYMBOL {
    SSR_COMMON
    unsigned aliasKey;          // 0x33
    unsigned attr;              // 0x37
    unsigned attr2;             // 0x3b
    unsigned char rest[99 - 0x3f];
} SSR;

typedef struct CGNODE {
    char field_0[0x14];
    void *callees;              // 0x14
} CGNODE;

typedef struct SSR_FUNC {
    SSR_COMMON
    unsigned f33;
    unsigned attr;              // 0x37
    unsigned attr2;             // 0x3b
    unsigned char f3f[0x50 - 0x3f];
    unsigned flags50;           // 0x50
    unsigned short ltcgProgress;// 0x54
    unsigned short f56;         // 0x56
    unsigned exOff;             // 0x58
    unsigned syOff;             // 0x5c
    unsigned frameSize;         // 0x60
    unsigned char f64[0x88 - 0x64];
    CGNODE *cg;                 // 0x88
    unsigned ordinal;           // 0x8c
    unsigned char f90[0xa0 - 0x90];
    unsigned fa0;               // 0xa0
} SSR_FUNC;
#pragma pack(pop)

#define SSR_AT(s, ty, off) (*(ty *)((char *)(s) + (off)))

struct MODULE {
    char *name;                // 0
    char field_0[0x2a4];
    char pchSig[8];             // 0x2a8
    unsigned field_2b0;         // 0x2b0
    void *field_2c8;            // 0x2c8
    void *field_2cc;            // 0x2cc
    unsigned field_32c;         // 0x32c
    char field_330[0x64];
    char charflags;             // 0x394
    char field_395[0x398 - 0x395];
    char flags_398;
};

extern MODULE *tls_module;      // the module of this thread
extern __declspec(thread) char *tls_0;
extern int NoCodeGenPass;
extern int LongTypeIndex;
extern int Ltcg;
extern SSR *Entry;
extern int SsrHasRefs;
extern int SsrLongRefs;
extern int GetFileHash;
extern int PchHasSig;
extern int SegHasAttrs;
extern int RefTIHashTable;
extern void *DynInitList;
extern void *InitRefList;
extern unsigned LabelCounter;
extern unsigned SsrOrdinal;
extern char LastRecKind;
extern unsigned LastRecByte;
extern unsigned LastFileKey;
extern char *LastFileName;
extern void *DynInitFree;
extern void *InitRefFreeList;
extern void *SymKeyFreeList;


struct SSRREFN { unsigned key; struct SSRREFN *next; };
struct SSRREFS { struct tagSYMBOL *owner; struct SSRREFS *next; struct SSRREFN *refs; };

#define Tmp_bufname ((char *)tls_0 + 0x1858)

unsigned long keyread(tagILMAP *);
long loread(tagILMAP *);
unsigned short shread(tagILMAP *);
unsigned long long_read();
void zsread(tagILMAP *, char *, int);
void zswread(tagILMAP *, char *, int);
void nread(tagILMAP *, int, char *);
char *symnames(SSR *, char *, int);
SSR *newsym(int, int, int);
char *getmem(unsigned, unsigned);
SSR *symlook(unsigned long, MODULE *);
void read_015(SSR *);
void read_024(SSR *, int);
void read_comment(tagILMAP *, int);
CORSIG *ReadCorSig(tagILMAP *, int, int);
void add_import(SSR *);
CGNODE *CgAddNode(SSR *);
unsigned ssr_sizeof(int);
void CreateSsrAlignment(SSR *);
void to_be_emitted(SSR *);
void SsrFree(SSR *);
void SsrTryAddEntryPredefinedInfo(SSR *);
void SsrMapSectionAttributes(SSR *, int, int);
void ReadWarningInfo(tagILMAP *, short *, int);
struct warning_struct;
void MscProcessWarnings(struct warning_struct *);
char *pstrdup(const char *, int);
void *MscListNew(int, int, void **);
void *init_hashtab(int, int, void *);
void put_hashtab(void *, unsigned long, unsigned long);
void insertfilename(void *, int, int, int);
void ModOpenPch(void *, char *);
MODULE *ModNew(char *, int);
void *InitializePDB(char *, int);
tagILMAP *ModGetILMap(void *, void *, void *, int);
void BinHeaderGetIl(char *, tagILMAP *);
void read_gloil_header();
void getsym(int);
void warning_sz(int, int, char *, unsigned short *, void *);
unsigned short *SSGetUnameW(SSR *);
void ICE(int);
int strncmp_imp(const char *, const char *, int);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

// @ 0x10124930 open 35% partial: the whole record-reader was ported from the 2005 compiler's readsym (all record kinds), but the 2012-only fields, managed/COM additions and exact record layouts are not reconstructed
SSR *__fastcall readsym(tagILMAP *map, int isGlobal, int inl, int arg4)
{
    union { tagSYMBOL s; SSR_FUNC f; unsigned char raw[0xc4]; } buf;
    char Tmp_wbufname[0x104];
    char kind = map->read();
    char local = *map->cursor;
    int pool = (NoCodeGenPass != 0) ? 0 : 4;
    int sharedWithOther = 0;
    SSR *ns;
    SSR *r;
    unsigned a, fl;

    switch (kind) {
    case 1: case 2: case 0x1a: {
        unsigned k, feType;
        memset(&buf, 0, 0xc2);
        local = map->read();
        buf.s.cls = 1;
        buf.s.key = keyread(map);
        if (kind == 0x1a) {
            SSR_AT(&buf, unsigned, 0x37) |= 0x200000;
            buf.s.subcls = 0x26;
            buf.s.name = 0;
            Tmp_bufname[0] = 0;
            read_015(&buf.s);
            buf.s.attr = (buf.s.attr & 0xfffe7e9f) | 0x4080;
        } else {
            buf.s.subcls = map->read();
            zsread(map, Tmp_bufname, 0x1020);
            read_015(&buf.s);
            map->read();
            SSR_AT(&buf, char, 0x5e) = local;
            buf.s.attr = (buf.s.attr & ~0x1c000u) | (((int)map->read() << 14) & 0x1c000);
            buf.s.attr = (buf.s.attr & ~0x1e0u) | (((int)map->read() << 5) & 0x1e0);
        }
        a = buf.s.attr;
        buf.s.size = loread(map);
        fl = keyread(map);
        k = (a >> 5) & 0xf;
        if (k == 6 || k == 7) {
            a = (a & 0xfffffe3f) | 0x20 | 0x200;
        } else if (k == 9) {
            a = (a & 0xfffffe7f) | 0x60 | 0x200;
        } else if (k == 8) {
            a = (a & 0xfffffe5f) | 0x440;
        }
        buf.s.attr = a;
        buf.s.flags = fl;
        if ((fl & 0x200) == 0) {
            buf.s.seg = 0;
        } else {
            buf.s.seg = symlook(keyread(map), tls_module);
        }
        if ((tls_module->charflags & 0x40) != 0 && (fl & 0x400) != 0 && Entry != 0) {
            buf.s.seg = Entry->seg;
            if ((Entry->flags & 0x20) != 0)
                fl |= 0x20;
            fl |= 0x200;
            a = (a & 0xfffebfff) | 0x8000;
            buf.s.flags = fl;
            buf.s.attr = a;
        }
        if ((fl & 0x1000) != 0) {
            if (buf.s.seg == 0) {
                fl |= 0x200;
                buf.s.flags = fl;
            } else if (strncmp(buf.s.seg->name, ".tls$", 5) != 0) {
                warning_sz(1, 0x31a, Tmp_bufname, SSGetUnameW(buf.s.seg), ".tls$");
                buf.s.seg = (SSR *)tls_0;      // Tls
            } else {
                buf.s.seg = (SSR *)tls_0;
            }
        }
        feType = (LongTypeIndex == 0) ? (unsigned)(int)shread(map) : (unsigned)loread(map);
        buf.s.feType = feType;
        if ((fl & 0x2000000) != 0) {
            SSR_AT(&buf, CORSIG *, 0x4f) = ReadCorSig(map, isGlobal, pool);
            if (kind == 2)
                SSR_AT(&buf, CORSIG *, 0x6b) = ReadCorSig(map, isGlobal, pool);
        }
        if ((fl & 0x200000) != 0)
            SSR_AT(&buf, unsigned, 0x47) = loread(map);
        if (kind == 2) {
            unsigned v = loread(map);
            if (v != 0) {
                buf.s.attr |= 0x40000;
                SSR_AT(&buf, unsigned, 0x63) = v;
            }
        }
        if ((inl == 0 || (buf.s.cls == 1 && (((buf.s.attr >> 14) & 7) == 1 || ((buf.s.attr >> 14) & 7) == 3))) &&
            local > 0)
            pool = 0;
        if (Tmp_bufname[0] != 0) {
            if (Ltcg != 0 && isGlobal != 0 && pool == 4)
                pool = 0x10;
            buf.s.name = symnames(&buf.s, Tmp_bufname, pool);
        }
        ns = newsym(1, pool, 1);
        memcpy(ns, &buf, ssr_sizeof(buf.s.cls));
        CreateSsrAlignment(ns);
        if ((ns->flags & 0x400000) != 0) {
            SSR *t = symlook(keyread(map), tls_module);
            if ((t->flags & 0x20) != 0) {
                if (t->module != tls_module)
                    sharedWithOther = 1;
                struct LISTNODE { struct LISTNODE *next; SSR *sym; SSR *other; };
                LISTNODE *n = (LISTNODE *)MscListNew(4, 0xc, &DynInitFree);
                n->sym = ns;
                n->other = t;
                n->next = (LISTNODE *)DynInitList;
                DynInitList = n;
            }
        }
        if (SsrHasRefs != 0 && (ns->flags & 0x80) != 0) {
            unsigned cnt = (SsrLongRefs == 0) ? (unsigned)(unsigned short)shread(map) : loread(map);
            if (cnt != 0) {
                SSRREFS *head = 0;
                if (Entry != 0)
                    ICE(0x4d2);
                if (sharedWithOther == 0) {
                    head = (SSRREFS *)MscListNew(0, 0xc, &InitRefFreeList);
                    head->owner = ns;
                    head->next = (SSRREFS *)InitRefList;
                    InitRefList = head;
                }
                do {
                    cnt--;
                    if (sharedWithOther == 0) {
                        SSRREFN *n = (SSRREFN *)MscListNew(0, 8, &SymKeyFreeList);
                        n->key = keyread(map);
                        shread(map);
                        n->next = head->refs;
                        head->refs = n;
                    } else {
                        keyread(map);
                        shread(map);
                    }
                } while (cnt != 0);
            }
        }
        if (sharedWithOther == 0) {
            if ((ns->attr & 0x400) != 0)
                add_import(ns);
        } else {
            ns->seg = 0;
            SsrFree(ns);
            LastRecKind = ' ';
        }
        return ns;
    }
    case 3: {
        local = map->read();
        if (local > 0)
            pool = 0;
        r = newsym(3, pool, 1);
        r->cls = 3;
        SSR_AT(r, char, 0x47) = local;
        r->key = keyread(map);
        r->subcls = map->read();
        zsread(map, Tmp_bufname, 0x1020);
        shread(map);
        SSR_AT(r, unsigned, 0x3b) = 0;
        SSR_AT(r, unsigned, 0x43) = (SSR_AT(r, unsigned, 0x43) & ~1u) | ((map->read() >> 2) & 1);
        if (Tmp_bufname[0] == 0)
            SSR_AT(r, unsigned, 0x3f) = LabelCounter++;
        else
            r->name = symnames(r, Tmp_bufname, pool);
        return r;
    }
    case 4: case 0xe: case 0x10: {
        unsigned key = keyread(map);
        char subcls;
        unsigned k;
        subcls = map->read();
        r = newsym(4, 4, 1);
        r->subcls = subcls;
        r->cls = 4;
        r->key = key;
        zsread(map, Tmp_bufname, 0x1020);
        read_015(r);
        r->attr = (r->attr & ~0x1e0u) | (((int)map->read() << 5) & 0x1e0);
        k = (r->attr >> 5) & 0xf;
        if (k == 7 || k == 9)
            r->attr = (r->attr & 0xfffffebf) | 0x2a0;
        else if (k == 10)
            r->attr = (r->attr & 0xfffffe9f) | 0x480;
        SSR_AT(r, unsigned, 0x3c) = loread(map);
        r->flags = keyread(map);
        if ((tls_module->flags_398 & 0x80) != 0)
            SSR_AT(r, void *, 0x4c) = getmem(4, 0x1d);
        if ((r->flags & 0x200) == 0)
            r->seg = (SSR *)SSR_AT(tls_module, void *, 0x2cc);
        else
            r->seg = symlook(keyread(map), tls_module);
        r->feType = (LongTypeIndex == 0) ? (int)shread(map) : (int)loread(map);
        if ((r->flags & 0x2000000) != 0)
            SSR_AT(r, CORSIG *, 8) = ReadCorSig(map, isGlobal, pool);
        if ((r->flags & 0x200000) != 0) {
            SSR_AT(r, unsigned char, 0x14) = map->read();
            SSR_AT(r, unsigned, 0x10) = loread(map);
        }
        if (kind == 0xe) {
            SSR_FUNC *fn = (SSR_FUNC *)r;
            unsigned n;
            r->attr |= 0x4000;
            if ((r->flags & 0x200000) != 0)
                fn->fa0 = loread(map);
            fn->exOff = loread(map);
            fn->syOff = loread(map);
            fn->ltcgProgress = shread(map);
            fn->flags50 = keyread(map) & 0xfffffffb;
            fn->f56 = shread(map);
            r->flags |= (tls_module->charflags >> 0xb) & 0x20;
            if ((fn->flags50 & 0x1000) != 0) {
                CGNODE *cg = CgAddNode(r);
                n = (SsrLongRefs == 0) ? (unsigned)(unsigned short)shread(map) : loread(map);
                while (n != 0) {
                    struct CALLEE { unsigned key; unsigned short cnt; CALLEE *next; };
                    CALLEE *c = (CALLEE *)getmem(4, 0xc);
                    n--;
                    c->key = keyread(map);
                    c->cnt = shread(map);
                    c->next = (CALLEE *)cg->callees;
                    cg->callees = c;
                }
            }
            fn->ordinal = (unsigned short)SsrOrdinal;
            SsrOrdinal++;
        } else if (kind == 0x10) {
            r->attr |= 0x8000;
            ((SSR_FUNC *)r)->flags50 = keyread(map);
        }
        r->name = symnames(r, Tmp_bufname, (Ltcg == 0) ? 4 : 0x10);
        if ((r->attr & 0x400) != 0)
            add_import(r);
        SsrTryAddEntryPredefinedInfo(r);
        return r;
    }
    case 5:
        r = newsym(5, pool, 1);
        SSR_AT(r, SSR *, 0x3b) = symlook(keyread(map), tls_module);
        if (SSR_AT(r, SSR *, 0x3b) == 0)
            ICE(0x5cc);
        r->key = keyread(map);
        r->size = loread(map);
        r->subcls = map->read();
        r->feType = (LongTypeIndex == 0) ? (int)shread(map) : (int)loread(map);
        return r;
    case 7:
        local = map->read();
        if (local > 0)
            pool = 0;
        r = newsym(7, pool, 1);
        r->key = keyread(map);
        zsread(map, Tmp_bufname, 0x1020);
        r->name = symnames(r, Tmp_bufname, pool);
        read_015(r);
        map->read();
        r->size = loread(map);
        r->attr = (r->attr & ~0x1e0u) | (((int)map->read() << 5) & 0x1e0);
        r->offset = loread(map);
        r->feType = (LongTypeIndex == 0) ? (int)shread(map) : (int)loread(map);
        SSR_AT(r, unsigned, 0x5a) = keyread(map);
        {
            int v = loread(map);
            if (v != 0) {
                r->attr |= 0x40000;
                SSR_AT(r, int, 0x63) = v;
            }
        }
        CreateSsrAlignment(r);
        to_be_emitted(r);
        return r;
    case 8:
        local = map->read();
        if (local > 0)
            pool = 0;
        r = newsym(8, pool, 1);
        r->key = keyread(map);
        zsread(map, Tmp_bufname, 0x1020);
        r->name = symnames(r, Tmp_bufname, pool);
        r->feType = (LongTypeIndex == 0) ? (int)shread(map) : (int)loread(map);
        read_015(r);
        map->read();
        r->size = loread(map);
        read_024(r, 0);
        CreateSsrAlignment(r);
        to_be_emitted(r);
        return r;
    case 9:
        r = newsym(9, pool, 1);
        r->key = keyread(map);
        zsread(map, Tmp_bufname, 0x1020);
        SSR_AT(r, unsigned char, 0x4d) = map->read();
        r->name = symnames(r, Tmp_bufname, 4);
        zsread(map, Tmp_bufname, 0x1020);
        SSR_AT(r, char *, 0x3b) = pstrdup(Tmp_bufname, 0);
        SSR_AT(r, unsigned, 0x53) = (SegHasAttrs == 0) ? 0 : long_read();
        SsrMapSectionAttributes(r, 0, 0);
        SSR_AT(r, unsigned char, 0x4b) = (SSR_AT(r, char, 0x4d) != 1);
        return r;
    case 10: {
        int n;
        SSR_AT(tls_module, unsigned, 0x32c) = loread(map);
        zswread(map, Tmp_wbufname, 0x104);
        if (Tmp_wbufname[0] != 0) {
            unsigned char *sig = 0;
            if (PchHasSig != 0) {
                int i;
                SSR_AT(tls_module, unsigned, 0x2b0) = loread(map);
                sig = (unsigned char *)tls_module + 0x2a8;
                for (i = 0; i < 8; i++)
                    sig[i] = map->read();
            }
            ModOpenPch(sig, Tmp_wbufname);
        }
        for (n = loread(map); n != 0; n--) {
            char c = map->read();
            read_comment(map, c);
        }
        return 0;
    }
    case 6:
        return 0;
    case 0xb:
        local = map->read();
        if (local > 0)
            pool = 0;
        r = newsym(0xb, pool, 1);
        r->key = keyread(map);
        zsread(map, Tmp_bufname, 0x1020);
        r->name = symnames(r, Tmp_bufname, pool);
        map->read();
        r->feType = (LongTypeIndex == 0) ? (int)shread(map) : (int)loread(map);
        to_be_emitted(r);
        return r;
    case 0xd:
        LastRecKind = '\r';
        LastRecByte = map->read();
        return 0;
    case 0x12: {
        unsigned char nlen = 0, hashlen = 0;
        unsigned char fhash[40];
        LastRecKind = kind;
        LastFileKey = keyread(map);
        zsread(map, Tmp_bufname, 0x30a);
        if (GetFileHash != 0) {
            nlen = map->read();
            hashlen = map->read();
            if (nlen != 0)
                nread(map, nlen, (char *)fhash);
        }
        LastFileName = Tmp_bufname;
        insertfilename(fhash, 0, nlen, hashlen);
        return 0;
    }
    case 0x18: {
        short warnings[0x72];
        ReadWarningInfo(map, warnings, 0);
        MscProcessWarnings((struct warning_struct *)warnings);
        LastRecKind = 0x18;
        return 0;
    }
    case 0x19: {
        MODULE *saved = tls_module;
        unsigned v;
        keyread(map);
        zswread(map, Tmp_wbufname, 0x104);
        v = long_read();
        if ((v & 7) != 0) {
            if ((v & 5) != 0)
                tls_module->charflags &= ~2;
            tls_module = ModNew(saved->name, 0);
            tls_module->charflags = (tls_module->charflags & ~2u) | (((unsigned)v * 2) & 2) | 1;
            *(void **)((char *)tls_module + 0x2c8) = InitializePDB(Tmp_wbufname, 0);
            ModGetILMap((char *)tls_module + 0x258, *(void **)((char *)tls_module + 0x254), 0, 0);
            BinHeaderGetIl("gl", (tagILMAP *)((char *)tls_module + 0x258));
            map = ModGetILMap((char *)tls_module + 0x258, *(void **)((char *)tls_module + 0x254), 0, 0);
            read_gloil_header();
            getsym(0);
            tls_module = saved;
            map = ModGetILMap((char *)saved + 0x258, *(void **)((char *)saved + 0x254), 0, 0);
        }
        LastRecKind = 0x19;
        return 0;
    }
    case 0x1b: {
        unsigned key1 = loread(map);
        unsigned key2 = loread(map);
        if (RefTIHashTable == 0)
            RefTIHashTable = (int)init_hashtab(4, 0x7f, 0);
        put_hashtab((void *)RefTIHashTable, key1, key2);
        LastRecKind = 0x1b;
        return 0;
    }
    default:
        ICE(0x6c8);
        return 0;
    }
}
