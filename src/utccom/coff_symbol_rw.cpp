// build: /GS
#include <excpt.h>
#include <stddef.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

struct FileRecord {
    char field_0[4];
    unsigned long value;
};
struct SectionRecord {
    char field_0[0x24];
    int section;
    char field_28[12];
    unsigned long value;
};
struct SymbolRecord {
    char field_0[8];
    unsigned long value;
    char field_c[4];
    unsigned char storageClass;
};
struct tagMOD {
    char field_0[0x2d8];
    unsigned __int64 fileToken;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
};
struct CoffEntry {
    enum Kind { File = 1, Section = 2 } kind;
    int sectionNumber;
    tagSYMBOL *symbol;
    union {
        FileRecord *file;
        SectionRecord *section;
        SymbolRecord *record;
    };
};
struct CCOFFSym {
    CoffEntry *entry;
    char field_4[0x14];
    struct XCOFFSymRW {
        virtual long __stdcall StorageClass(unsigned char *);
        virtual long __stdcall Value(unsigned long *);
        virtual long __stdcall SetValue(unsigned long);
        virtual long __stdcall ISection(int *);
        virtual long __stdcall TkFile(unsigned __int64 *);
    } iface;
};

template<class Owner, class Interface>
inline Owner *owner(Interface *iface)
{
    return (Owner *)((char *)iface - offsetof(Owner, iface));
}

// @ 0x10187cf0 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::StorageClass(unsigned char *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        CoffEntry *entry = self->entry;
        unsigned char storage;
        switch (entry->kind) {
        case CoffEntry::File: storage = 0x67; break;
        case CoffEntry::Section: storage = 3; break;
        default: storage = entry->record->storageClass;
        }
        *out = storage;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10188780 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::ISection(int *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        CoffEntry *entry = self->entry;
        int section;
        switch (entry->kind) {
        case CoffEntry::File: section = -2; break;
        case CoffEntry::Section: section = entry->section->section; break;
        default: section = entry->sectionNumber;
        }
        *out = section;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1018a260 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::Value(unsigned long *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        CoffEntry *entry = self->entry;
        unsigned long value;
        switch (entry->kind) {
        case CoffEntry::File: value = entry->file->value; break;
        case CoffEntry::Section: value = entry->section->value; break;
        default: value = entry->record->value;
        }
        *out = value;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10193c10 forced 0,1,2,5,7,11,3,4,6/8,9,10
long __stdcall CCOFFSym::XCOFFSymRW::SetValue(unsigned long value)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        CoffEntry *entry = self->entry;
        switch (entry->kind) {
        case CoffEntry::File: entry->file->value = value; break;
        case CoffEntry::Section: entry->section->value = value; break;
        default: entry->record->value = value;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x10189de0 forced 0,1,2,4,6,10,3,5/7,8,9
long __stdcall CCOFFSym::XCOFFSymRW::TkFile(unsigned __int64 *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        tagSYMBOL *symbol = self->entry->symbol;
        *out = symbol && symbol->module ? symbol->module->fileToken : 0;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

struct _GUID;
struct ICOFFSymTabRO;
struct IEnumContrib {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Next(unsigned long, void **, unsigned long *) = 0;
    virtual long __stdcall Skip(unsigned long) = 0;
    virtual long __stdcall Reset() = 0;
};
extern "C" const _GUID _GUID_6ec1c970_911f_11d1_a712_0060083e8c78;
extern "C" const _GUID _GUID_cbdfd0d0_b21f_11d1_a71b_0060083e8c78;
struct CCOFF {
    int ExternalQueryInterface(const _GUID *, void **);
};
struct CC2 {
    CCOFF *coff;
    char field_4[0x14];
    struct XCOFFObj {
        virtual long __stdcall GetSymbolTableRO(ICOFFSymTabRO **);
        virtual long __stdcall EnumContrib(IEnumContrib **);
    } iface;
};

// @ 0x100f74a0 forced 0,2,6,1/3,4,5
long __stdcall CC2::XCOFFObj::GetSymbolTableRO(ICOFFSymTabRO **out)
{
    CC2 *self = owner<CC2>(this);
    __try {
        self->coff->ExternalQueryInterface(&_GUID_cbdfd0d0_b21f_11d1_a71b_0060083e8c78, (void **)out);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f73b0 forced 0,2,6,1/3,4,5
long __stdcall CC2::XCOFFObj::EnumContrib(IEnumContrib **out)
{
    CC2 *self = owner<CC2>(this);
    __try {
        self->coff->ExternalQueryInterface(&_GUID_6ec1c970_911f_11d1_a712_0060083e8c78, (void **)out);
        (*out)->Reset();
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
