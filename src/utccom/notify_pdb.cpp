// build: /EHs-c-
struct _GUID;
extern "C" const _GUID _GUID_47bfade0_1ca7_4b72_83db_018c5a316b54;
struct IUnknown {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct ILinkNotify2 : IUnknown {
    virtual void __stdcall slot_c() = 0;
    virtual long __stdcall UpdateStatus(unsigned long, unsigned long) = 0;
    virtual long __stdcall NotifyPdb(IUnknown *) = 0;
};
class rwlock;
extern rwlock *ErrorReportingLock;
class InitLinkNotify;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    operator T();
};
extern SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;
struct tagPDBFILELIST;
unsigned long ModEnumerateOneExternalFilename(tagPDBFILELIST *, unsigned short *, unsigned);

class CEnumExternalFilenames {
    void *buffer;
    unsigned size, index, field_c, refs;
    struct XEnumExternalFilenames { virtual void __stdcall slot_0(); } first;
    struct XEnumExternalFilenames2 { virtual void __stdcall slot_0(); } second;
public:
    static void *operator new(unsigned);
    __forceinline CEnumExternalFilenames()
    {
        size = 0;
        buffer = 0;
        field_c = 0;
        index = 0;
        refs = 0;
    }
    int ExternalQueryInterface(const _GUID *, void **);
    void *AllocBuffer(int);
};

// @ 0x10194590 forced 0,1,3,4,5,6,2; conv ??2CEnumExternalFilenames@@SIPAXI@Z dead=0; conv ??B?$SingletonPtr@PAUILinkNotify2@@$E?ErrorReportingLock@@3PAVrwlock@@AVInitLinkNotify@@@@QAEPAUILinkNotify2@@XZ dead=0
void WpaNotifyPdbToLinker(tagPDBFILELIST *list)
{
    CEnumExternalFilenames *names = new CEnumExternalFilenames;
    IUnknown *enumerator;
    if (names && names->ExternalQueryInterface(&_GUID_47bfade0_1ca7_4b72_83db_018c5a316b54,
                                              (void **)&enumerator)) {
        unsigned count = ModEnumerateOneExternalFilename(list, 0, 0);
        unsigned short *buffer = (unsigned short *)names->AllocBuffer(count);
        ModEnumerateOneExternalFilename(list, buffer, count);
        ILinkNotify2 *notify = pLinkNotify;
        IUnknown *p = enumerator;
        notify->NotifyPdb(p);
        p->Release();
    }
}
