extern "C" __declspec(dllimport) unsigned __int64 __stdcall InterlockedCompareExchange64(
    volatile unsigned __int64 *, unsigned __int64, unsigned __int64);
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;
    unsigned short ticks;
    char field_62[0x1e];
    tagSYMBOL *nextEntry;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern volatile unsigned __int64 g_103e7f80;

// @ 0x1019a050 exact
unsigned __int64 LtcgInlClassify()
{
    g_103e7f80 = 0;
    for (tagSYMBOL *entry = Eentry_list.value; entry; entry = entry->nextEntry) {
        if (entry->flags & 0x20) {
            __int64 add = (unsigned short)entry->ticks;
            unsigned __int64 old;
            do {
                old = g_103e7f80;
            } while (InterlockedCompareExchange64(&g_103e7f80, old + add, old) != old);
        }
    }
    return g_103e7f80;
}
