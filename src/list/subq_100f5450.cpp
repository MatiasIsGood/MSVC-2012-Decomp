// LiModuleEnd (list.obj): finishes every module's listing and prints the buffered lines.
#include <map>
#include <set>

struct tagMOD;
struct tagSYMBOL;
struct LISTER_BUFFER {
    char field_0[0x10];
    void *field_10;
};

struct UListBufferSort {
    bool operator()(LISTER_BUFFER *a, LISTER_BUFFER *b) const { return a < b; }
};

typedef std::set<LISTER_BUFFER *, UListBufferSort> BufferSet;
typedef std::map<tagMOD *, BufferSet> ModuleBuffers;

struct tagMOD {
    tagMOD *next;           // 0x00
    int field_4;            // 0x04
    char field_8[0x38c];
    unsigned flags394;      // 0x394
};
struct Lister {
    void *vtable;           // 0x00
    int field_4;
};

extern tagMOD *ModListHead;
extern int g_103e7f64;
extern __declspec(thread) char tls_0[];

void *__fastcall LiPrintSegEnd(void *p);
void __fastcall LiPrintEnd();
void __fastcall LiInsertListerBuffer(void *context, tagSYMBOL *sym);
void __fastcall walk_syms_with_context(int kind, void *context, void (*callback)(void *, tagSYMBOL *));
void __fastcall Unspill(LISTER_BUFFER *buffer);
void __fastcall sub_101ce7e0(tagMOD *module);
void __fastcall Print(LISTER_BUFFER *buffer);
extern "C" void __fastcall freemem(int pool);

// @ 0x100f5450 open 71% other: the hot 40-byte part (g_103e7f64 guard, freemem(8)) is in place; the 328-byte cold body is an STL map<tagMOD*, set<LISTER_BUFFER*>> walk written with the real headers, but its exact pool allocator/comparator instantiations and the seg-end/virtual-call sequence are not reproduced
void __fastcall LiModuleEnd()
{
    if (g_103e7f64 != 0) {
        ModuleBuffers buffers;
        char *state = tls_0;
        __assume(state != 0);
        void *seg = LiPrintSegEnd(*(void **)(state + 0x9894));
        *(void **)(state + 0x9894) = seg;
        for (tagMOD *module = ModListHead; module != 0; module = module->next) {
            *(int *)(state + 0x84c) = module->field_4;
            if (module->flags394 & 1) {
                BufferSet empty;
                buffers.insert(std::make_pair(module, empty));
            }
        }
        walk_syms_with_context(0, &buffers, LiInsertListerBuffer);
        for (tagMOD *module = ModListHead; module != 0; module = module->next) {
            *(int *)(state + 0x84c) = module->field_4;
            if (!(module->flags394 & 1))
                continue;
            *(tagMOD **)(state + 0x848) = module;
            BufferSet &set = buffers[module];
            for (BufferSet::iterator it = set.begin(); it != set.end(); ) {
                LISTER_BUFFER *buffer = *it;
                Unspill(buffer);
                Print(buffer);
                delete buffer;
                ++it;
            }
        }
        ((Lister *)*(void **)(state + 0x989c))->vtable;
        (*(void (__fastcall **)(void *))(*(void **)(state + 0x989c)))(*(void **)(state + 0x989c));
        LiPrintEnd();
    }
    freemem(8);
}

