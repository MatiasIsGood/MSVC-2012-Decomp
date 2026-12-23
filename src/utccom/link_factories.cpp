// build: ltcg /Ob1 /EHs-c-
#include <stddef.h>
#include <stdlib.h>

struct _GUID;
struct ILinkDataRO;
struct IEnumExternalFilenames;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
extern "C" const _GUID _GUID_f086c023_b794_43df_a99d_e25fad972db2;
void LtcgGetContribContentsRW(void *, void *);
void LtcgGetContribSectionName(void *, void *);
void LtcgGetExternalFilenames(void *);
int LtcgGetCOFFFileName(void *, void *);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

// Both allocation functions ignore the incoming size in the linked image.
struct CLinkData {
    void *buffer;
    int field_4, size, field_c, field_10;
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } ro;
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } rw;
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    void *AllocBuffer(int);
    __forceinline CLinkData() {
        field_10 = 0;
        buffer = 0;
        size = 0;
        field_c = 0;
    }
};

void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

struct CObjectContrib {
    CObjectContrib();
    void *contribution;
    int field_4;
    struct XObjectContrib {
        virtual long __stdcall SzSectionName(ILinkDataRO **);
        virtual long __stdcall PbContentsRO(ILinkDataRO **);
        virtual long __stdcall RgLineNo(ILinkDataRO **);
    } iface;
};

// Out-of-line construction emits the interface vtable, keeping the virtual
// methods on their public stdcall convention in the whole-program link.
CObjectContrib::CObjectContrib() : contribution(0), field_4(0) {}

// @ 0x100f5ab0 forced 0,1,3,5,6,2,4
long __stdcall CObjectContrib::XObjectContrib::SzSectionName(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CObjectContrib *owner = (CObjectContrib *)((char *)this - offsetof(CObjectContrib, iface));
    LtcgGetContribSectionName(owner->contribution, data);
    return 0;
}

// @ 0x100f5a40 forced 0,1,3,5,6,2,4
long __stdcall CObjectContrib::XObjectContrib::PbContentsRO(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CObjectContrib *owner = (CObjectContrib *)((char *)this - offsetof(CObjectContrib, iface));
    LtcgGetContribContentsRW(owner->contribution, data);
    return 0;
}

// @ 0x10224aa0 exact
long __stdcall CObjectContrib::XObjectContrib::RgLineNo(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    data->AllocBuffer(0);
    return 0;
}

struct CCOFFSym {
    CCOFFSym();
    void *symbol;
    int field_4[5];
    struct XCOFFSymRW {
        virtual long __stdcall SzFile(ILinkDataRO **);
    } symRW;
};

CCOFFSym::CCOFFSym() : symbol(0) {}

// @ 0x10224c20 exact
long __stdcall CCOFFSym::XCOFFSymRW::SzFile(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CCOFFSym *owner = (CCOFFSym *)((char *)this - offsetof(CCOFFSym, symRW));
    return LtcgGetCOFFFileName(owner->symbol, data) ? 0 : 0x80004005;
}

struct CEnumExternalFilenames {
    int field_0, field_4, field_8, field_c, field_10;
    struct XEnumExternalFilenames {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } first;
    struct XEnumExternalFilenames2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } second;
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CEnumExternalFilenames() {
        field_4 = 0;
        field_0 = 0;
        field_c = 0;
        field_8 = 0;
        field_10 = 0;
    }
};

void *CEnumExternalFilenames::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[5];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CEnumExternalFilenames));
}

struct CC2 {
    CC2();
    struct XObjFile2 {
        virtual long __stdcall EnumExternalFilenames(IEnumExternalFilenames **);
    } objFile;
};

CC2::CC2() {}

// @ 0x10194760 forced 0,1,3,5,7,8,2,4,6
long __stdcall CC2::XObjFile2::EnumExternalFilenames(IEnumExternalFilenames **out)
{
    CEnumExternalFilenames *files = new CEnumExternalFilenames;
    if (!files)
        return 0x8007000e;
    if (!files->ExternalQueryInterface(&_GUID_f086c023_b794_43df_a99d_e25fad972db2, (void **)out))
        return 0x80004002;
    LtcgGetExternalFilenames(files);
    return 0;
}
