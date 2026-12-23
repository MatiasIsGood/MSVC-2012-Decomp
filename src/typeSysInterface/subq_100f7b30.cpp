// @ 0x100f7b30 open 52% layout: 1230 of 1278 bytes are cold, the option-name strings are only known as g_1002xxxx (contents not recoverable here), and the original's error paths are shared blocks reached by jumps, which this project forbids so ours restructure them.
// TypeSystem::ReadConfiguration: reads the type-system options from a
// configuration file, one option per line.

struct tagBV;
struct _iobuf;
typedef _iobuf FILE;

extern tagBV *g_103f33dc;
extern int g_103f33d4;
extern int g_103f33d8;
extern char g_103f33e0[];
extern char g_103f34e8[];

extern int fTypesAreClosedByDefault;
extern int fEasyDebugHelper;

extern char g_10028754[];      // the fopen mode
extern char g_10028320[];      // the token format
extern char g_100283bc[];      // the value format
extern char g_1002ac18[];      // "closed types" option
extern char g_1002aca8[];      // its value
extern char g_1002acb0[];      // its value prefix
extern char g_1002ad9c[];      // "easy debug" option
extern char g_1002b9bc[];
extern char g_1002b9b4[];
extern char g_1002af08[];      // "type dump file" option
extern char g_1002b098[];      // "devirt param file" option
extern char g_1002b274[];      // "close exception" option
extern char g_1002b288[];
extern char g_1002b600[];      // "unknown option" format
extern char g_1002aba8[];      // error formats
extern char g_1002acb8[];
extern char g_1002ad30[];
extern char g_1002ac30[];
extern char g_1002ae28[];
extern char g_1002aea0[];
extern char g_1002adb0[];
extern char g_1002af90[];
extern char g_1002b008[];
extern char g_1002af18[];
extern char g_1002b140[];
extern char g_1002b1d0[];
extern char g_1002b0b8[];
extern char g_1002b380[];
extern char g_1002b400[];
extern char g_1002b488[];
extern char g_1002b510[];
extern char g_1002b590[];
extern char g_1002b308[];
extern char g_1002b7c8[];
extern char g_1002b830[];
extern char g_1002b838[];
extern char g_1002b89c[];
extern char g_1002b638[];
extern char g_1002b6c8[];
extern char g_1002b748[];
extern char *closenessExceptions;

void SetDefaultConfiguration();
int GetTypeWithVftables(char *name);
int SbvSetBit(void *bv, unsigned bit);

extern "C" int __cdecl _wfopen_s(FILE **, const unsigned short *, const unsigned short *);
extern "C" int __cdecl _wprintf(const unsigned short *, ...);
extern "C" int __cdecl printf(const char *, ...);
extern "C" int __cdecl _strcmpi(const char *, const char *);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" int __cdecl _strcpy_s(char *, unsigned, const char *);
extern "C" int __cdecl _fgetc(FILE *);
extern "C" int __cdecl _isspace(int);
extern "C" int __cdecl _fscanf_s(FILE *, const char *, ...);

namespace TypeSystem {

void __fastcall ReadConfiguration(unsigned short * const name)
{
    FILE *fp;
    char buf[0x800];
    int closedSeen = 0;
    int easySeen = 0;
    int dumpSeen = 0;
    int devirtSeen = 0;
    int option;

    SetDefaultConfiguration();
    if (!name)
        return;
    if (_wfopen_s(&fp, (const unsigned short *)name, (const unsigned short *)g_10028754) != 0) {
        _wprintf((const unsigned short *)g_1002aba8, name, fp);
        return;
    }
    closedSeen = easySeen = dumpSeen = devirtSeen = 0;
    for (;;) {
        int bad = 0;
        if (_fscanf_s(fp, g_10028320, buf, 0x800) == -1)
            break;
        if (_strcmpi(buf, g_1002ac18) == 0) {
            if (closedSeen || _fscanf_s(fp, g_100283bc, buf, 0x800) == -1 || memcmp(buf, g_1002acb0, 5) != 0) {
                bad = 1;
            } else {
                fTypesAreClosedByDefault = memcmp(buf, g_1002aca8, 7) == 0;
                closedSeen = 1;
            }
        } else if (_strcmpi(buf, g_1002ad9c) == 0) {
            if (easySeen || _fscanf_s(fp, g_100283bc, buf, 0x800) == -1) {
                bad = 1;
            } else if (_strcmpi(buf, g_1002b9bc) == 0 || _strcmpi(buf, g_1002b9b4) == 0) {
                fEasyDebugHelper = memcmp(buf, g_1002b9bc, 5) == 0;
                easySeen = 1;
            }
        } else if (_strcmpi(buf, g_1002af08) == 0) {
            if (dumpSeen || _fscanf_s(fp, g_100283bc, buf, 0x800) == -1) {
                bad = 1;
            } else {
                _strcpy_s(g_103f33e0, 0x104, buf);
                dumpSeen = 1;
            }
        } else if (_strcmpi(buf, g_1002b098) == 0) {
            if (devirtSeen || _fscanf_s(fp, g_100283bc, buf, 0x800) == -1) {
                bad = 1;
            } else {
                _strcpy_s(g_103f34e8, 0x104, buf);
                devirtSeen = 1;
            }
        } else if (_strcmpi(buf, g_1002b274) == 0) {
            if (!dumpSeen) {
                _wprintf((const unsigned short *)g_1002b288, name);
                return;
            }
            do
                option = _fgetc(fp);
            while (option != -1 && _isspace(option));
            if (option != '=') {
                bad = 1;
            } else if (_fscanf_s(fp, g_10028320, buf, 0x800) == -1) {
                break;
            } else {
                int *type = (int *)GetTypeWithVftables(buf);
                if (type)
                    SbvSetBit(closenessExceptions, *(unsigned *)type);
            }
        } else {
            printf(g_1002b600, buf);
            do
                option = _fgetc(fp);
            while (option != -1 && option != '\n' && (option == '\\' || _isspace(option)));
        }
        if (bad) {
            _wprintf((const unsigned short *)g_1002acb8, name);
            _wprintf((const unsigned short *)g_1002ad30);
            return;
        }
    }
    SetDefaultConfiguration();
    _wprintf((const unsigned short *)g_1002b838, name);
    _wprintf((const unsigned short *)g_1002b89c);
}
}
