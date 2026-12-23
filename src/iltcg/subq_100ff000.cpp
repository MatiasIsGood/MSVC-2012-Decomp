// @ 0x100ff000 open 72% layout: the 2012 source's file-mapping paths are in the cold piece and local slots/registers differ (tls_850 cached, off reused for the section count)
// LTCG object-file IL import (iltcg.obj): map the object a /GL module came from and walk its sections;
// the ".cil$" ones hold the IL. 2005: MSVC-2005-Decomp/c2/iltcg.c IltcgInit.
// build: ltcg /EHs-c-

struct tagMOD;
struct tagOBJMAPLIST;

namespace objf {
class Section;
class ObjectCode;
class SectionEnum;
}

template<class T> class RefPtr {
    T *p;
    void Release();
public:
    RefPtr() : p(0) {}
    ~RefPtr() { Release(); }
    T *operator->() const { return p; }
    T **operator&() { return &p; }
};

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> ILMapThreshold;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;

namespace objf {
class Section {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
};
class ObjectCode {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int GetSectionCount();                  // 0x2c
    virtual void slot12();
    virtual void GetSectionEnum(SectionEnum **);    // 0x34
    static __declspec(dllimport) bool __cdecl FCreateFromBytesW(
        RefPtr<ObjectCode> &, unsigned long, unsigned char *, unsigned long,
        const unsigned short *, const unsigned short *, unsigned long, unsigned long);
};
class SectionEnum {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Next();                            // 0x08
    virtual void Current(Section **);               // 0x0c
};
}

struct tagOBJMAPLIST {
    char field_0[0x4c];
    unsigned sizes[8], offsets[8];
};

struct ModuleEntry {
    int value;                                      // +0
    int field_4;
    int field_8;
};
struct tagMOD {
    char field_0[0x230];
    int base;                                       // 0x230
    int offsets[7];                                 // 0x234
    char field_250[0x10];
    ModuleEntry entries[8];                         // 0x260
};
extern __declspec(thread) tagMOD *tls_850;

unsigned char *LtcgMapFile(unsigned short *, unsigned long, unsigned long, unsigned *, int);
tagOBJMAPLIST *LtcgNewObj(tagMOD *);
unsigned long UtcCOMGetCilObjHeaderSize(char *);
void IltcgProcessSection(RefPtr<objf::Section> &, tagOBJMAPLIST *, unsigned char *);
extern "C" __declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *, unsigned long,
                                                           unsigned long, void *, unsigned long,
                                                           unsigned long, void *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

void __fastcall IltcgInit(unsigned short *name, unsigned long end, unsigned long off)
{
    RefPtr<objf::ObjectCode> code;
    objf::SectionEnum *sections = 0;
    RefPtr<objf::Section> item;
    unsigned size = 0;
    unsigned char *map;
    tagOBJMAPLIST *obj;
    unsigned hdrSize;
    int mapped = 1;

    if (g_fLowMemForFileMapping.value != 0)
        mapped = 0;
    else if (end != 0) {
        void *h = CreateFileW(name, 0x80000000, 1, 0, 3, 0, 0);
        if (h != (void *)-1) {
            unsigned long high;
            unsigned fileSize = GetFileSize(h, &high);
            if (fileSize != -1) {
                size = fileSize;
                CloseHandle(h);
                mapped = ILMapThreshold.value / 2 >= fileSize;
            }
        }
    }
    if (!mapped) {
        unsigned rem = end % AllocationGranularity.value;
        map = LtcgMapFile(name, end - rem, off + rem, &size, 0);
    } else {
        g_fRetryOnFileMapFailure.value = 1;
        map = LtcgMapFile(name, 0, 0, &size, 0);
        g_fRetryOnFileMapFailure.value = 0;
    }
    if (!map)
        return;
    hdrSize = UtcCOMGetCilObjHeaderSize((char *)(map + end));
    off -= hdrSize;
    obj = LtcgNewObj(tls_850);
    objf::ObjectCode::FCreateFromBytesW(code, 0xc13, map, size, name, 0, end + hdrSize, off);
    off = code->GetSectionCount();
    code->GetSectionEnum(&sections);
    if (off > 0) {
        do {
            sections->Next();
            sections->Current(&item);
            IltcgProcessSection(item, obj, map);
        } while (--off);
    }
    sections->slot0();
    tagMOD *m = tls_850;
    m->offsets[0] = m->entries[0].value - m->base;
    m->offsets[1] = m->entries[1].value - m->base;
    m->offsets[2] = m->entries[2].value - m->base;
    m->offsets[3] = m->entries[3].value - m->base;
    m->offsets[4] = m->entries[4].value - m->base;
    m->offsets[5] = m->entries[5].value - m->base;
    m->offsets[6] = m->entries[6].value - m->base;
}


