// build: /Zc:wchar_t- /Ob1
// @ 0x101b13d0 open 86% frame: ours has an ebp frame (push ebp/mov ebp,esp) where the original uses only ebx/esi/edi; block order differs
// ModOpenPch: find or create the PCH record for `name` with signature `id` and attach it to the module.
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD;
struct rwlock;
struct tagILMAP {
    char *cursor, *start;
    unsigned size;
};
struct tagPCHFILELIST {
    tagPCHFILELIST *next;   // 0x00
    unsigned short *name;   // 0x04
    tagILMAP map;           // 0x08
    unsigned short *path;   // 0x14
    int field_18;           // 0x18
    tagMOD *owner;          // 0x1c
    int ownerName;          // 0x20
    char *signature;        // 0x24
};
struct tagMOD {
    char field_0[8];
    unsigned short *name;      // 0x08
    char field_c[0x2a4];
    tagPCHFILELIST *pch;       // 0x2b0
    char field_2b4[0xd4];
    unsigned char flags_388;   // 0x388
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern rwlock *global_symtab_lock;
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;
extern __declspec(thread) tagMOD *tls_850;
void __fastcall ModPchAdjustPath(tagPCHFILELIST *);
tagILMAP *__fastcall ModMapPch(tagPCHFILELIST *);
int __fastcall ModPchMatches(unsigned short *, char *, tagPCHFILELIST *);
char *__fastcall p2malloc(unsigned);
unsigned short *__fastcall p2wcsdup(const unsigned short *);
void warning(int, int, ...);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void *, size_t, const void *, size_t);

void __fastcall ModOpenPch(unsigned short *name, char *id)
{
    tagPCHFILELIST *p;
    for (p = PchList.value; p != 0; p = p->next) {
        if (ModPchMatches(name, id, p) != 0) {
            tagMOD *m = tls_850;
            m->pch = p;
            if ((m->flags_388 & 0x40) == 0)
                return;
            if (p->owner == 0) {
                p->owner = m;
                return;
            }
            if (p->ownerName == 0)
                warning(1, 0x2d7, name, m->name, p->owner->name);
            else {
                p->owner = (tagMOD *)p->ownerName;
                p->ownerName = (int)p2wcsdup(m->name);
            }
            return;
        }
    }
    p = (tagPCHFILELIST *)p2malloc(0x28);
    p->path = p2wcsdup(name);
    p->name = p->path;
    p->next = 0;
    p->owner = 0;
    p->ownerName = 0;
    p->signature = 0;
    p->field_18 = 0;
    p->map.cursor = 0;
    p->map.start = 0;
    p->map.size = 0;
    tls_850->pch = p;
    if (Ltcg.value == 0)
        ModMapPch(p);
    if ((tls_850->flags_388 & 0x40) != 0) {
        if (p->ownerName == 0)
            warning(1, 0x2d7, name, tls_850->name, p->owner->name);
        else {
            p->owner = (tagMOD *)p->ownerName;
            p->ownerName = (int)p2wcsdup(tls_850->name);
        }
    }
    if (id != 0) {
        p->signature = (char *)p2malloc(8);
        memcpy_s(p->signature, 8, id, 8);
    }
    p->next = PchList.value;
    PchList.value = p;
}
