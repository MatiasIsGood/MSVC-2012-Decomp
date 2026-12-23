// Converts a CIL image to an object file (ltcg.obj).

struct tagILMAP {
    char field_0[0x29c];
};
struct tagPCH;
struct tagMOD;

extern wchar_t *Basename;
extern int ECoff;
extern int g_103e7760;
extern int g_103e775c;
extern int g_103e771c;
extern int IsCorModule;
extern int g_103e7f90;
extern tagMOD *MainMod;
extern int g_100176e0, g_100176e8, g_100176f4, g_100176f8, g_10017700, g_10017704;
extern int g_1001770c, g_10017710, g_10017718, g_10017720, g_10016770;
extern int g_100163f4, g_1001771c, g_10017728, g_100163bc;
extern int g_103e7678;

void *p2malloc(unsigned size);
int ilmap_open(tagILMAP *, int, wchar_t *);
void read_gloil_header(tagILMAP *);
void ilmap_close(tagILMAP *);
void obj_start();
void coff_directive(int, int, int);
void CilWriteFlags(int, int);
void *il_file(wchar_t *, int);
void *CilToObj(void *, int, int);
void IfilePutNbytes(int *, int, int);
void ModGetPchData();
void ModReleasePchs();
extern "C" void __cdecl free(void *);
void nread(void *, void *, int);
wchar_t *p2wcsdup(wchar_t *);
int UncMaxStrLenInCodepage(unsigned short *, int);
int WideCharToMultiByte(int, int, unsigned short *, int, char *, int, char *, int *);

// @ 0x1012e490 open 24% partial: ilmap open/header, the UTF-16 name conversion and the obj header only; the il_file/CilToObj emission tail and the PCH path are not reconstructed
void __fastcall LtcgCilToObj(int count, unsigned short **names)
{
    tagILMAP map;
    char **conv;
    int i;

    conv = (char **)p2malloc(count * 4);
    ((int *)&map)[0] = (int)conv;
    ((int *)&map)[0x1c] = 0;
    ECoff = 0;
    ilmap_open(&map, g_100176e0, Basename);
    read_gloil_header(&map);
    if (g_103e7760 & 0x10) {
        // CIL input: convert the UTF-16 names to the ANSI code page
        for (i = 0; i < count; i++) {
            unsigned short *name = names[i];
            int len = UncMaxStrLenInCodepage(name, 0xfde9);
            conv[i] = (char *)p2malloc(len);
            WideCharToMultiByte(0xfde9, 0, name, -1, conv[i], len, 0, 0);
        }
    }
    ilmap_close(&map);
    obj_start();
    coff_directive(g_100176e8, g_100176e8, 0);
    CilWriteFlags(count, (int)conv);
    for (i = 0; i < count; i++)
        free(conv[i]);
}
