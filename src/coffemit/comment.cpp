// Writing the COFF fake comment (coffemit.obj).
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)

struct tagIFILE;
struct tagSYMBOL;
extern __declspec(thread) tagIFILE* tls_58ec;
extern tagIFILE* g_103e6fc8;
tagIFILE* __fastcall IfileCreate(int, int, tagSYMBOL*);
void __fastcall IfilePutNbytes(const char*, unsigned, int);

// @ 0x101b66b0 exact
void __fastcall CoffObjComment(char* comment)
{
    tagIFILE* f = g_103e6fc8;
    if (!f) {
        f = IfileCreate((int)comment, 0, 0);
        g_103e6fc8 = f;
    }
    tls_58ec = f;
    IfilePutNbytes(comment, strlen(comment) + 1, 0);
}
