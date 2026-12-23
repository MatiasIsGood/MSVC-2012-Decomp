// @ 0x10136540 open 79%
// wpabu.obj: the per-entry body of the bottom-up whole-program pass.

struct tagCALLGRAPHNODE;
struct tagSYMBOL;

struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
};

struct tagMOD {
    char field_0[4];
    char *name;                     // 0x04
    char field_8[0x10];
    unsigned field_18;              // 0x18
    unsigned field_1c;              // 0x1c
    char field_20[0x368];
    unsigned char flags;            // 0x388
};

struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                 // 0x08
    char field_c[0x4c];
    tagCALLGRAPHNODE *node;         // 0x58
    unsigned char flags;            // 0x5c
    char field_5d[0x51];
    unsigned field_ae;              // 0xae
};

extern __declspec(thread) tagMOD *tls_850;   // the module being compiled
extern __declspec(thread) char *tls_854;     // its name

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

void __fastcall startproc(tagSYMBOL *);
void __fastcall endproc();
tagFUNC *__fastcall dop2_GetInitialTuples();
void __fastcall WpaBottomUpProcessFunc(tagFUNC *);
void __fastcall CgExamineFunc(tagFUNC *, tagCALLGRAPHNODE *);
void __fastcall PogoFunctionInit(tagSYMBOL *);
void __fastcall PogoCgPrePass(int);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();

void __fastcall WpaBottomUpCore(tagSYMBOL *entry, tagSYMBOL *)
{
    int pogoEntry = PogoMasterFlag.value != 0 && !(entry->field_ae & 0x800);
    if ((entry->flags & 0x20) || pogoEntry) {
        tagMOD *mod = entry->module;
        tls_850 = mod;
        if (!(mod->flags & 4)) {
            unsigned old18 = mod->field_18;
            unsigned old1c = mod->field_1c;
            tls_854 = mod->name;
            startproc(entry);
            if (PogoMasterFlag.value)
                PogoFunctionInit(entry);
            tagFUNC *f = dop2_GetInitialTuples();
            if (f) {
                if (PogoMasterFlag.value)
                    PogoCgPrePass(pogoEntry);
                else
                    CgExamineFunc(f, f->symbol->node);
                WpaBottomUpProcessFunc(f);
            }
            if (PogoMasterFlag.value == 2 && pogoEntry)
                PogoDbCloseFunction();
            tls_850->field_18 = 0;
            tls_850->field_1c = 0;
            endproc();
            tls_850 = mod;
            mod->field_18 = old18;
            mod->field_1c = old1c;
        }
    }
}
