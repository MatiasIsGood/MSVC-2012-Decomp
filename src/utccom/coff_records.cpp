// build: /GS
#include <excpt.h>
#include <stddef.h>

struct _EXCEPTION_POINTERS;
struct tagSYMBOL;
struct tagCOFF_PHYSSECT;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
int CoffGetAuxSymCount(void *);
void LtcgGetSymComdat(tagSYMBOL *, int *, unsigned char *);
unsigned long WriteReloc(tagCOFF_PHYSSECT *, unsigned long, char *);
int CoffCopySectionContent(void *, char *, unsigned);

// Each COM interface is embedded in an owner that holds the backing record.
template<class Owner, class Interface>
inline Owner *owner(Interface *iface)
{
    return (Owner *)((char *)iface - offsetof(Owner, iface));
}

struct AuxRecord {
    unsigned long tagIndex;
    unsigned long totalSize;
    unsigned long checkSum;
    unsigned short number;
    unsigned char selection;
};
struct AuxEntry {
    char field_0[12];
    AuxRecord *record;
};
struct CCOFFAuxSym {
    struct XCOFFAuxSym {
        virtual long __stdcall MiscTotalSize(unsigned long *);
        virtual long __stdcall TagIndex(unsigned long *);
        virtual long __stdcall CheckSum(unsigned long *);
        virtual long __stdcall SelType(unsigned char *);
    };
    AuxEntry *entry;
    unsigned field_4;
    XCOFFAuxSym iface;
};

struct SymbolRecord {
    char field_0[14];
    unsigned short type;
    char field_10[20];
    int section;
};
struct SymbolEntry {
    int kind;
    int section;
    int field_8;
    SymbolRecord *record;
};
struct CCOFFSym {
    struct XCOFFSymRW {
        virtual long __stdcall SetISection(int);
        virtual long __stdcall Type(unsigned short *);
        virtual long __stdcall CAuxSym(unsigned char *);
    };
    SymbolEntry *entry;
    char field_4[20];
    XCOFFSymRW iface;
};
struct CPublicSym {
    struct XPublicSym {
        virtual long __stdcall FComdat(int *, unsigned char *);
        virtual long __stdcall ISym(unsigned __int64 *);
    };
    union { tagSYMBOL *symbol; int index; };
    unsigned field_4;
    XPublicSym iface;
};
struct CObjectContrib {
    struct XObjectContrib {
        virtual long __stdcall RgRelocsEx(unsigned char *, unsigned long);
        virtual long __stdcall PbContents(unsigned char *, unsigned long, unsigned long *);
    };
    tagCOFF_PHYSSECT *section;
    unsigned field_4;
    XObjectContrib iface;
};

// The owner is found before the __try in all of these: the original loads `this` before it stores the try level.
// @ 0x101ad320 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::MiscTotalSize(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->totalSize;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101ad370 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::TagIndex(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->tagIndex;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x101961c0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::CheckSum(unsigned long *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->checkSum;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10198060 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::SelType(unsigned char *out)
{
    CCOFFAuxSym *self = owner<CCOFFAuxSym>(this);
    __try {
        *out = self->entry->record->selection;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10194d00 forced 0,1,3,5,9,2,4/6,7,8
long __stdcall CCOFFSym::XCOFFSymRW::SetISection(int section)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        SymbolEntry *entry = self->entry;
        // A switch gives the two decrements used to dispatch the section case.
        switch (entry->kind) {
        case 2:
            entry->record->section = section;
            break;
        default:
            entry->section = section;
        }
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a580 forced 0,1,3,5,9,2,4/6,7,8
long __stdcall CCOFFSym::XCOFFSymRW::Type(unsigned short *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        SymbolEntry *entry = self->entry;
        *out = entry->kind > 2 ? entry->record->type : 0;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1018a4a0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFSym::XCOFFSymRW::CAuxSym(unsigned char *out)
{
    CCOFFSym *self = owner<CCOFFSym>(this);
    __try {
        *out = (unsigned char)CoffGetAuxSymCount(self->entry);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x10199780 forced 0,2,6,1/3,4,5
long __stdcall CPublicSym::XPublicSym::FComdat(int *comdat, unsigned char *selection)
{
    CPublicSym *self = owner<CPublicSym>(this);
    __try {
        LtcgGetSymComdat(self->symbol, comdat, selection);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x1019b2d0 forced 0,2,6,1/3,4,5
long __stdcall CPublicSym::XPublicSym::ISym(unsigned __int64 *out)
{
    CPublicSym *self = owner<CPublicSym>(this);
    __try {
        *out = self->index;
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5e30 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::RgRelocsEx(unsigned char *buffer, unsigned long)
{
    CObjectContrib *self = owner<CObjectContrib>(this);
    __try {
        WriteReloc(self->section, 0, (char *)buffer);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}

// @ 0x100f5940 open 85% other: unnamed SEH filter at 0x102d24e6; size passed where LTCG pushes ecx
long __stdcall CObjectContrib::XObjectContrib::PbContents(unsigned char *buffer, unsigned long size,
                                                        unsigned long *written)
{
    CObjectContrib *self = owner<CObjectContrib>(this);
    __try {
        *written = CoffCopySectionContent(self->section, (char *)buffer, size);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
