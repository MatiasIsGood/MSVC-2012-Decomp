// Prints a run of equal floating-point values to the listing, with the decimal value as a comment.
typedef unsigned short wchar;
struct IOBUF {
    char *next;
    int count;
    char *base;
};
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl strcat_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl _snprintf_s(char *to, unsigned size, unsigned count, const char *format, ...);
__declspec(dllimport) int __cdecl _vsnwprintf_s(wchar *to, unsigned size, unsigned count, const wchar *format, char *args);
__declspec(dllimport) int __cdecl fprintf(IOBUF *file, const char *format, ...);
__declspec(dllimport) int __cdecl fgetc(IOBUF *file);
__declspec(dllimport) int __cdecl ungetc(int c, IOBUF *file);
__declspec(dllimport) char *__cdecl fgets(char *to, int size, IOBUF *file);
__declspec(dllimport) int __cdecl fseek(IOBUF *file, long offset, int origin);
__declspec(dllimport) long __cdecl ftell(IOBUF *file);
__declspec(dllimport) char *__cdecl strchr(const char *text, int c);
__declspec(dllimport) void __cdecl free(void *memory);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codepage, unsigned long flags, const wchar *from, int count, char *to, int size, const char *, int *);
unsigned __cdecl strlen(const char *text);
}
#pragma intrinsic(strlen)
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
void LiStartComment();
#pragma pack(push, 1)
struct initil {
    char field_0[8];
    int kind;
    unsigned short size;
    union {
        unsigned char byte;
        unsigned short word;
        long number;
        struct {
            long low;
            long high;
        } pair;
    } data;                     // 0xe
    int field_16;
    int count;                  // 0x1a
};
#pragma pack(pop)
struct THREAD {
    char field_0[0x98a0];
    int column;
};
extern __declspec(thread) THREAD tls_0;
extern const char g_10028320[], g_1002853c[], g_1002862c[], g_10028634[], g_10028638[], g_10028644[], g_1002864c[],
    g_10028650[], g_10028654[], g_10028664[], g_1002866c[], g_10028674[];
// @ 0x101cf2a0 forced frame align pad
void LiPrintFloatObject(int type, char *data, long count)
{
    switch (type) {
    default:
        __assume(0);
    case 0x1008:
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028650);
        LiSetColumn(16);
        if (count != 1)
            tls_0.column += LiPrint(g_10028638, count);
        tls_0.column += LiPrint(g_10028654, ((long *)data)[1], ((long *)data)[0]);
        if (count != 1)
            tls_0.column += LiPrint(g_1002853c);
        LiSetColumn(48);
        LiStartComment();
        tls_0.column += LiPrint(g_1002864c, *(double *)data);
        break;
    case 0x1004:
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028634);
        LiSetColumn(16);
        if (count != 1)
            tls_0.column += LiPrint(g_10028638, count);
        tls_0.column += LiPrint(g_10028644, *(long *)data);
        if (count != 1)
            tls_0.column += LiPrint(g_1002853c);
        LiSetColumn(48);
        LiStartComment();
        tls_0.column += LiPrint(g_1002864c, *(float *)data);
        break;
    }
}
