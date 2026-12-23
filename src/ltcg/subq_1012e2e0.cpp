// @ 0x1012e2e0 open 76%
// build: /GS
// ltcg.obj: CilWriteFlags - writes the .cil$fg section of the IL object: count the
// argument classes, then emit each argument. Guided by the 2005 compiler's
// CilWriteFlags (MSVC-2005-Decomp/c2/ltcg.c), mapped onto 17.00's helpers.
#include <stdlib.h>
#include <string.h>

int __fastcall newkey();
void *__fastcall newseg(char *name, char *type, int key, int align, int flags);
void __fastcall seginit(void *seg);
void __fastcall coff_setsection(void *seg);
int __fastcall CilCheckFlag(unsigned index, char **argv);
void __cdecl CoffWriteLong(int value);
void __fastcall IfilePutNbytes(const char *data, unsigned size, int checksum);

extern char *g_1001772c;    // 0x1001772c: "ILFILE"
extern char *g_10017734;    // 0x10017734: ".cil$fg"
extern "C" char *__cdecl _fullpath(char *absPath, const char *relPath, size_t maxLength);

void __fastcall CilWriteFlags(unsigned argc, char **argv)
{
    unsigned i;
    int count;
    char *seg;

    seg = (char *)newseg(g_10017734, g_1001772c, newkey(), 4, 1);
    seginit(seg);
    *(unsigned *)(seg + 0x43) = 1;
    coff_setsection(seg);

    count = 0;
    for (i = 1; i < argc; ) {
        int c = CilCheckFlag(i, argv);
        if (c > 1) {
            if (c == 2) { i += 2; continue; }
            i += 1;
            continue;
        }
        count++;
        i++;
    }
    CoffWriteLong(count);

    for (i = 1; i < argc; ) {
        int c = CilCheckFlag(i, argv);
        switch (c) {
        case 0:
            IfilePutNbytes(argv[i], (unsigned)strlen(argv[i]) + 1, 0);
            i++;
            break;
        case 1: {
            char full[0x104];
            char *p;
            IfilePutNbytes(argv[i], (unsigned)strlen(argv[i]) + 1, 0);
            i++;
            if (i == argc)
                break;
            p = _fullpath(full, argv[i], 0x104);
            if (p == 0)
                p = argv[i];
            IfilePutNbytes(p, (unsigned)strlen(p) + 1, 0);
            i++;
            break;
        }
        case 2:
            i += 1;
            break;
        case 3:
            i += 2;
            break;
        }
    }
}
