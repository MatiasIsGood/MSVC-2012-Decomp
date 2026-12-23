// Functions of mod.obj, gc.obj and bp.obj.
#include <string.h>
#include "mod.h"
#include "tuple.h"

// ---- mod.obj ----

struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key, l2Key;
    static tagSSRMAP *NewMap(tagSYMBOL *, unsigned long);
};
extern __declspec(thread) tagSSRMAP *tls_448;
extern __declspec(thread) void *tls_854;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

tagSYMBOL *__fastcall ModPutL2Ssr(tagSYMBOL *);

template <class T> __forceinline T *MscListNew(int pool, T **free)
{
    T *node;
    if (free && *free) {
        node = *free;
        *free = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(4, sizeof(T));
    }
    return node;
}
