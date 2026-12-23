// @ 0x100f4610 open 41% partial: only the outer module-list walk (TLS save/restore of tls_850, per-module init list, sorted getmem(8,0xc) nodes, inlined ModRemoveFromEeList/Eentry append and strcmp) is reconstructed; the second half of the original (0x100f4704..) is not
#include "tuple.h"

struct tagMOD;
struct tagSYMBOL {
    char field_0[0x80];
    tagSYMBOL *eeNext;       // 0x80
    tagSYMBOL **eeLink;      // 0x84
    char field_88[5];
    unsigned char flags_8d;  // 0x8d
};
struct tagMOD {
    tagMOD *next;            // 0x00
    unsigned id;             // 0x04
    char field_8[0x1c];
    void *field_24;          // 0x24
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned tls_854;
extern char g_10018870[];
struct SortNode {
    SortNode *next;          // 0x00
    void *field_4;           // 0x04
    void *field_8;           // 0x08
};
tagSYMBOL *SsrInitGetFirstSymbolic(void *);
char *getmem(unsigned, unsigned);
void __fastcall assert(const char *file, int line);

// Puts the initializers of every module in evaluation order and adds the
// symbols to the Eentry list.
void __fastcall SsrSortInitializerEvalOrder(tagSYMBOL *sym, tagSYMBOL *list)
{
    SortNode *sorted = 0;
    tagSYMBOL *tail = list;
    tagSYMBOL *saved = sym;
    tagMOD *savedMod = tls_850;
    tagSYMBOL *found = 0;
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->id;
        for (void *init = tls_850->field_24; init; ) {
            SortNode *node = (SortNode *)init;
            if (sorted) {
                char *a = *(char **)((char *)sorted->field_8 + 0xc);
                char *b = *(char **)((char *)node->field_4 + 0xc);
                a = *(char **)(a + 4);
                b = *(char **)(b + 4);
                if (a != b) {
                    while (*a == *b) {
                        if (!*a)
                            break;
                        a++;
                        b++;
                    }
                    if (*a > *b) {
                        init = node->next;
                        continue;
                    }
                }
            }
            SortNode *entry = (SortNode *)getmem(8, 0xc);
            entry->field_8 = *(void **)((char *)node->field_4 + 4);
            entry->field_4 = sorted;
            if (sorted) {
                entry->next = sorted->next;
                if (sorted->next)
                    sorted->next->next = entry;
                else
                    sorted->next = entry;
            }
            if ((tagSYMBOL *)sorted == tail)
                tail = (tagSYMBOL *)entry;
            sorted = entry;
            init = node->next;
        }
    }
    tls_850 = savedMod;
    tagSYMBOL *sym0 = (tagSYMBOL *)Eentry_list.value;
    if (found) {
        tagSYMBOL *s = SsrInitGetFirstSymbolic(*(void **)((char *)found + 8));
        while (s) {
            if (!(s->flags_8d & 4)) {
                s->flags_8d |= 4;
                if (s != saved) {
                    if (s->eeLink) {
                        *s->eeLink = s->eeNext;
                        if (s->eeNext)
                            s->eeNext->eeLink = s->eeLink;
                    }
                    s->eeNext = 0;
                    s->eeLink = 0;
                    if (!Eentry_list.value) {
                        Eentry_list.value = s;
                        s->eeNext = 0;
                        s->eeLink = (tagSYMBOL **)sym0;
                    } else {
                        tagSYMBOL **link = &tail->eeNext;
                        *link = s;
                        s->eeLink = link;
                        tail = s;
                    }
                }
            }
            s = SsrInitGetFirstSymbolic(*(void **)((char *)found + 8));
        }
    }
}
