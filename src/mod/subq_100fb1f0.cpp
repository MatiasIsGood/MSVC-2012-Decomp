// mod.obj: ModGetILMap - map (or promote) the IL section a file/object needs.
// Reference: MSVC-2005-Decomp\c2\mod.c ModGetILMap (same function).
struct tagILMAP {
    unsigned char *base;   // 0
    unsigned char *cur;    // 4
    unsigned aux;          // 8
};
struct tagFILEMAPLIST {
    tagFILEMAPLIST *prev;  // 0
    tagFILEMAPLIST *next;   // 4
    char *name;            // 8
    char field_c[8];
    void *mapped;          // 0x14
    char field_18[4];
    unsigned idflags;      // 0x1c
};
struct tagOBJMAPLIST {
    char field_0[0xc];
    unsigned char *base[8]; // 0x0c
    char field_2c[0x20];
    unsigned size[8];      // 0x4c
    char field_6c[0x40];
    int state[8];          // 0xac
};
struct tagMOD12 {
    char field_0[0x250];
    int ltcgFileId;        // 0x250
};
class rwlock12 {
public:
    void *lock;            // 0
    long count;            // 4
    unsigned owner;        // 8
};
extern rwlock12 *global_symtab_lock;
extern int Ltcg;
extern tagFILEMAPLIST *FileMapList, *FileMapListEnd;
extern unsigned long g_103e7f9c;
extern __declspec(thread) tagMOD12 *tls_850;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(void *);
void __fastcall ModRepointILPtrs(unsigned long);
void __fastcall LtcgPromoteFile(tagFILEMAPLIST *);
unsigned __fastcall LtcgMapILSection(char *, tagOBJMAPLIST *, int, int);
void __fastcall LtcgPromoteObj(tagOBJMAPLIST *);
unsigned __fastcall roundUp(unsigned);
void __fastcall Release(void *);

// @ 0x100fb1f0 open 38% partial: the Ltcg guard, the exclusive lock acquire/release around the file map list, the ModRepointILPtrs/ltcgFileId path and the obj->state/base/size mapping are sketched; the file-list relink (FileMapList/FileMapListEnd), UnmapViewOfFile/roundUp path and the 8-slot state loop are not
tagILMAP *__fastcall ModGetILMap(tagILMAP *map, tagFILEMAPLIST *file, tagOBJMAPLIST *obj, int kind)
{
    if (Ltcg != 0) {
        rwlock12 *lock = global_symtab_lock;
        unsigned thread = GetCurrentThreadId();
        if (lock->owner != thread) {
            AcquireSRWLockExclusive(&lock->lock);
            lock->owner = thread;
        }
        --lock->count;
        if (file->mapped != 0) {
            tagMOD12 *module = tls_850;
            if (((file->idflags << 8) >> 8) != (unsigned)module->ltcgFileId) {
                ModRepointILPtrs((unsigned long)file->mapped);
                module->ltcgFileId = (int)(file->idflags << 8) >> 8;
            }
            LtcgPromoteFile(file);
        } else if (obj->state[kind] == -1) {
            unsigned off = (unsigned)(map->cur - map->base);
            unsigned char *base;
            LtcgPromoteObj(obj);
            unsigned size = obj->size[kind];
            if (obj->state[kind] == -1) {
                base = (unsigned char *)LtcgMapILSection(file->name, obj, kind, 0);
                map->base = base;
                map->cur = base + off;
                map->aux = size;
            } else {
                base = obj->base[kind];
                map->base = base;
                map->cur = base + off;
                map->aux = size;
            }
        } else {
            unsigned char *nb = obj->base[kind];
            int off = (int)(map->cur - map->base);
            map->base = nb;
            map->cur = nb + off;
            map->aux = obj->size[kind];
            LtcgPromoteObj(obj);
        }
        if (--lock->count == 0) {
            lock->owner = 0;
            ReleaseSRWLockExclusive(&lock->lock);
        }
    }
    return map;
}

