#include <symtab.h>
extern __declspec(thread) FESYMMAP tls_858;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern __declspec(thread) tagSYMBOL *tls_dd24;
class BottomUpInformation {
public:
    static bool IsReadDeterministic(tagSYMBOL *);
};

// @ 0x1010bde0 forced 0,1,2,3,4,5,7,8,9,10,11,6
bool BottomUpInformation::IsReadDeterministic(tagSYMBOL *sym)
{
    tagTLS8 *state = (tagTLS8 *)(tls_0 + 8);
    if (!state || !state->field_6e4 ||
        (g_MTDependencyGraph.value->field_8 && (tls_dd24->flags & 0x400000)))
        return true;
    int safe = 0;
    FESYMMAP::MapEntry *entry = tls_858.buckets[sym->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        } while (entry);
    }
    if (entry)
        safe = entry->isBottomUpSafe;
    return safe ? true : false; // A direct comparison adds a redundant xor eax, eax.
}
