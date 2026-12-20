#include <stddef.h>
extern "C" __declspec(dllimport) unsigned short *__stdcall SysAllocString(const unsigned short *);
enum __MIDL___MIDL_itf_objint_0000_0000_0004 { };
typedef __MIDL___MIDL_itf_objint_0000_0000_0004 FilenameKind;

struct CEnumExternalFilenames {
    unsigned short *entries;
    int field_4, length, position, field_10, field_14;
    struct XEnumExternalFilenames2 {
        virtual long __stdcall Next(unsigned long, FilenameKind *, unsigned short **, unsigned long *);
    } iface;
};

// Each filename is preceded by a 32-bit kind in the UTF-16 buffer.
// @ 0x101acdf0 forced 0,2,10,11,12,3,4,6,7,8,9,1/5
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Next(unsigned long count,
    FilenameKind *kind, unsigned short **name, unsigned long *fetched)
{
    CEnumExternalFilenames *files = (CEnumExternalFilenames *)((char *)this - offsetof(CEnumExternalFilenames, iface));
    if (!files->entries)
        return 0x80004005;
    if (files->position >= files->length || !count) {
        *fetched = 0;
        return 0;
    }
    *name = SysAllocString(files->entries + files->position + 2);
    if (!*name) {
        *fetched = 0;
        return 0x8007000e;
    }
    *kind = *(FilenameKind *)(files->entries + files->position);
    *fetched = 1;
    files->position += 2;
    while (files->entries[files->position])
        ++files->position;
    ++files->position;
    return 0;
}
