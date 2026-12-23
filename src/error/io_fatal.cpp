// build: /Zc:wchar_t-
// The fatal error for a file that could not be read or written.

extern "C" __declspec(dllimport) int __cdecl __wcserror_s(unsigned short *buffer, unsigned size,
                                                          const unsigned short *text);
__declspec(noreturn) void __cdecl fatal(int code, ...);
void check_filename(unsigned short *name, unsigned size);

// Reports `code` with two texts and what errno means; the second text is the file's name.
// @ 0x101ed9b0 forced conv ?check_filename@@YIXPAGI@Z dead=1; unspill _file; reg _action$1 ebx
void io_fatal(int code, unsigned short *action, unsigned short *file)
{
    unsigned short reason[200];
    check_filename(file, 260);
    __wcserror_s(reason, 200, L"");
    fatal(code, action, file, reason);
}
