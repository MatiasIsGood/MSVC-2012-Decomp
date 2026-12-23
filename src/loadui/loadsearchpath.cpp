// build: /GS /Zc:wchar_t-
// Looks for a library of messages in each directory of the search path.
#define _DLL                                               // what /MD defines
#include <stdlib.h>
struct HINSTANCE__;
namespace VCUtil {
long LoadUILibrary(const wchar_t *directory, const wchar_t *file, unsigned long flags, HINSTANCE__ **library, wchar_t *path, unsigned length, wchar_t *language, wchar_t *(*choose)(wchar_t *, wchar_t *));
}
// @ 0x102233d0 forced frame align on; conv ?LoadUILibrary@VCUtil@@YIJPBG0KPAPAUHINSTANCE__@@PAGI2P6IPAG22@Z@Z dead=1,2,5,6,7
HINSTANCE__ *LoadSearchPath(wchar_t *path, unsigned)
{
    wchar_t *variable = 0;
    HINSTANCE__ *library = 0;
    wchar_t directory[260];
    _wdupenv_s(&variable, 0, L"PATH");
    wchar_t *text = variable;
    if (text && *text) {
        for (;;) {
            wchar_t letter;
            letter = *text;
            if (letter == L' ' || letter == L';') {
                text++;
                continue;
            }
            if (!letter)
                break;
            int count = 0;
            wchar_t *to = directory;
            do {
                if (letter == L';' || ++count >= 260)
                    break;
                text++;
                *to++ = letter;
                letter = *text;
            } while (letter);
            *to = 0;
            if (count && count < 260) {
                VCUtil::LoadUILibrary(directory, 0, 0, &library, path, 0, 0, 0);
                if (library)
                    break;
            }
            if (!*text)
                break;
        }
    }
    free(variable);
    return library;
}
