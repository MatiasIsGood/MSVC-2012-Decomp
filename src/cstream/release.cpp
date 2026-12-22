// Decrements the COM reference count of a CStream and frees it at zero.

// The global operator delete, called through its import. Its own declaration cannot be repeated as dllimport (C2375: the
// compiler has declared it already), so the function is named here by its public name.
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

class CStream {
public:
    virtual void QueryInterfaceStub();
    int pad_04;
    unsigned long refCount; // 0x08

    virtual unsigned long __stdcall Release();
};

// @ 0x101b3e10 forced 0,2/1
unsigned long __stdcall CStream::Release()
{
    unsigned long ref = --refCount;
    if (ref == 0)
        __identifier("??3@YAXPAX@Z")(this);     // delete this
    return ref;
}
