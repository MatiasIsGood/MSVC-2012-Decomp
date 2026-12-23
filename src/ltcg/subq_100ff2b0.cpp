// build: /GS
// Whether one ".cil$" section of a /GL object is routed into the module's IL slots.

struct tagFILEMAPLIST;
struct tagOBJMAPLIST;

struct tagILMAP {
    char *cursor;                                   // 0
    char *base;                                     // 4
    char *aux;                                      // 8
};

struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;                          // 0x254
    tagOBJMAPLIST *objects;                         // 0x258
    tagILMAP il[7];                                 // 0x25c: gl, sy, ex, in, db, md, f
    char field_2b0[0x388 - 0x2b0];
    unsigned flags_388;                             // 0x388
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
static __forceinline tagMOD *Module()
{
    tagMOD *module = ((tagMOD **)((void **)__readfsdword(0x2c))[tls_index])[0x850 / 4];
    __assume(module != 0);
    return module;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;

extern "C" __declspec(dllimport) int __cdecl strncmp(const char *a, const char *b, unsigned n);
int __cdecl memcmp(const void *a, const void *b, unsigned n);
void *__fastcall getmem(int pool, unsigned size);
unsigned short *__fastcall pwcsdup(const unsigned short *text, int pool);
void __fastcall zswread(tagILMAP *map, unsigned short *out, int capacity);
void __fastcall MscProcessSwitches();
void __fastcall ModSetModuleFlags(tagMOD *module);
void __fastcall LtcgBuildSegments();
tagILMAP *__fastcall ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void __fastcall read_gloil_header(tagILMAP *map);
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);

extern const char g_1001693c[];
extern const char g_100163c8[];
extern const unsigned short g_10028758[];
extern int Argc;
extern unsigned short **Argv;

// @ 0x100ff2b0 open 80% layout: whole body present; the original is a profiled build (cold blocks moved), its switch
// dispatches the case letters differently, and the 'g' arm shares the default path
void __fastcall LtcgProcessSection(char *name, unsigned char *data, unsigned int size)
{
    tagILMAP il;
    unsigned short w[0x401];
    if (strncmp(name, g_1001693c, 5) == 0) {
        switch (name[5]) {
        case 'd':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[4].cursor = (char *)data;
            Module()->il[4].base = (char *)data;
            Module()->il[4].aux = (char *)size;
            break;
        case 'e':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[2].cursor = (char *)data;
            Module()->il[2].base = (char *)data;
            Module()->il[2].aux = (char *)size;
            break;
        case 'f': {
            if (FcvtcilLoadingPch.value)
                break;
            il.base = (char *)data;
            il.aux = (char *)size;
            il.cursor = (char *)data;
            union { int n; unsigned char b[4]; } hdr;
            hdr.n = 0;
            hdr.b[0] = il.cursor[0];
            hdr.b[1] = il.cursor[1];
            hdr.b[2] = il.cursor[2];
            hdr.b[3] = il.cursor[3];
            il.cursor += 4;
            Argc = hdr.n + 1;
            Argv = (unsigned short **)getmem(4, Argc * 4);
            Argv[0] = 0;
            for (int i = 1; i < Argc; i++) {
                zswread(&il, w, 0x400);
                Argv[i] = pwcsdup(w, 4);
            }
            MscProcessSwitches();
            ModSetModuleFlags(Module());
            LtcgBuildSegments();
            break;
        }
        case 'g':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[0].cursor = (char *)data;
            Module()->il[0].base = (char *)data;
            Module()->il[0].aux = (char *)size;
            read_gloil_header(ModGetILMap(&Module()->il[0], Module()->files, Module()->objects, 0));
            break;
        case 'i':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[3].cursor = (char *)data;
            Module()->il[3].base = (char *)data;
            Module()->il[3].aux = (char *)size;
            break;
        case 'm':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[5].cursor = (char *)data;
            Module()->il[5].base = (char *)data;
            Module()->il[5].aux = (char *)size;
            break;
        case 'p':
            Module()->il[6].cursor = (char *)data;
            Module()->il[6].base = (char *)data;
            Module()->il[6].aux = (char *)size;
            Module()->flags_388 |= 0x40;
            break;
        case 's':
            if (FcvtcilLoadingPch.value)
                break;
            Module()->il[1].cursor = (char *)data;
            Module()->il[1].base = (char *)data;
            Module()->il[1].aux = (char *)size;
            break;
        }
    } else if (memcmp(name, g_100163c8, 9) != 0) {
        assert(g_10028758, 0x374);
    }
}
