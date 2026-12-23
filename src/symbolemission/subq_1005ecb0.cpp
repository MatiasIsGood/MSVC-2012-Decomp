// Symbol emission: adds a global symbol to its module's emit list (symbolemission.obj).
struct tagSYMLIST;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;                // 0x00
    char *name;                     // 0x04
    struct tagMOD *module;          // 0x08
    tagSYMBOL *segment;             // 0x0c
    char field_10[16];
    unsigned flags;                // 0x20
    unsigned field_24;
    unsigned long key;
    char field_2c[8];
    unsigned char kind;            // 0x34
    unsigned char field_35;
    unsigned char flags_36;        // 0x36
    void *initializer;
    unsigned flags_3b;             // 0x3b
    unsigned char storage_3f;      // 0x3f
    char field_40[11];
    volatile unsigned char field_4b;
    unsigned char field_4c;
    char field_4d[15];
    unsigned char flags_5c;        // 0x5c
    unsigned char field_5d;
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};

struct tagMOD {
    struct tagMOD *next;           // 0x00
    unsigned id;                   // 0x04
    char field_8[16];
    tagSYMLIST *emitHead;          // 0x18
    tagSYMLIST *emitTail;          // 0x1c
    char field_20[0x398 - 0x20];
    unsigned field_398;            // 0x398
};

class SymbolEmission {
    static void EmitGlobalSymbol(void *, tagSYMBOL *);
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern char g_10019408[];
extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
char *getmem(unsigned, unsigned);

// @ 0x1005ecb0 open 61%
void __fastcall SymbolEmission::EmitGlobalSymbol(void *p, tagSYMBOL *sym)
{
    unsigned one = 1;
    if (!(sym->flags_36 & one))
        return;
    if ((sym->flags_36 >> one) & one)
        return;
    unsigned kind = sym->kind;
    unsigned mask = 0x400000;
    if (kind == one) {
        unsigned storage = (sym->storage_3f >> one) & 7;
        if (storage == one || storage == 3)
            return;
        if (sym->flags & 0x4000)
            return;
        if ((sym->flags & mask) && sym->segment->field_4c == 0x1d)
            return;
        if ((sym->flags_3b >> 15) & one) {
            if (sym->flags_5c & 2) {
                if ((sym->flags_3b >> 16) & one)
                    return;
            } else if (sym->flags & mask) {
                return;
            }
        }
        unsigned sub = (sym->flags_3b >> 5) & 0xf;
        if (sub == 5 || sub == 3)
            return;
    }
    if (kind == 8 || kind == 7 || kind == 0xb)
        return;
    if (!p)
        return;
    tagMOD *module = sym->module;
    if ((module->field_398 & 2) || Ltcg.value != 0)
        return;
    tagSYMLIST *entry = (tagSYMLIST *)getmem(0x28, sizeof(tagSYMLIST));
    entry->next = 0;
    entry->symbol = sym;
    if (sym->name && !strncmp(sym->name, g_10019408, 12)) {
        entry->next = module->emitHead;
        module->emitHead = entry;
        if (!module->emitTail)
            module->emitTail = entry;
    } else {
        if (module->emitTail)
            module->emitTail->next = entry;
        else
            module->emitHead = entry;
        module->emitTail = entry;
    }
}
