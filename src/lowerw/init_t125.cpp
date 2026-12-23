// One-time initialization of the lowerer.
struct tagSYMBOL {
    char pad_0[0x43];
#pragma pack(push, 1)
    int field_43;                                  // unaligned in the original
#pragma pack(pop)
};

struct tagMOD {
    tagMOD *next;
    void *field_4;
    char pad_8[0x390];
    unsigned char flags_398;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;
extern __declspec(thread) void *tls_854;
extern const char g_1001661c[];
extern char g_1001ac30[];

void __fastcall WvmSetReferenceOpcodes();
void __fastcall WvmCreateIndirCallSymbol();
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *__fastcall seginit(tagSYMBOL *);

// @ 0x10197400 forced 0,1,2,3,4,5,7,6; frame align pad
void __fastcall WvmInit()
{
    WvmSetReferenceOpcodes();

    // Remember the last module looked at: the first with flag 2, if any has it.
    tagMOD *mod = ModListHead.value;
    while (mod) {
        tls_854 = mod->field_4;
        if (mod->flags_398 & 2)
            break;
        mod = mod->next;
    }
    if (!mod && !FWvmAmbientManaged.value)
        return;

    WvmCreateIndirCallSymbol();
    WvmFuncPtrRelocsKey.value = newkey();
    tagSYMBOL *seg = newseg(g_1001661c, g_1001ac30, WvmFuncPtrRelocsKey.value, 0x18, 1);
    seginit(seg);
    seg->field_43 = 4;
    FWvmMbRequiresIndir.value = 0;
}
