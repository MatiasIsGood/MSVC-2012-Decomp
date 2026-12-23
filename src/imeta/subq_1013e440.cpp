// @ 0x1013e440 open 75% frame: the original's 0x434 frame holds two 0x100-wchar buffers and more locals than this reconstruction (0x22c), the COM vtable argument setup and the runtime-release section are only approximated, and the block order is profile-driven (382 of 527 bytes are cold)
// build: /GS /Zc:wchar_t- /EHs-c- /Ob1
#pragma strict_gs_check(on)
struct IStream;
struct _GUID;
struct HINSTANCE__;
struct ICLRRuntimeInfo;
struct ICLRMetaHost;
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
extern "C" const _GUID IID_ICLRRuntimeInfo;
extern "C" const _GUID IID_ICLRMetaHost;
struct ClrUnknown {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};
struct ICLRMetaHostPolicy : ClrUnknown {
    virtual long __stdcall GetRequestedRuntime(unsigned flags, const unsigned short *binary, void *assembly,
                                              unsigned short *buffer, unsigned long *bufferLen,
                                              unsigned short *versionDir, unsigned long *versionDirLen,
                                              ICLRRuntimeInfo **info, const _GUID &iid, void *out);
};
struct ICLRMetaHost : ClrUnknown {
    virtual long __stdcall GetRuntime(const unsigned short *, const _GUID &, void **) = 0;
};
struct RuntimeInfoHolder {
    void *runtime;
};
class RuntimeRelease {
public:
    char field_0[4];
    long field_4;
    void *field_8;
    RuntimeRelease();
    ~RuntimeRelease();
    void Init(void *, unsigned long);
    void Release();
};
namespace LegacyActivationShim { namespace Util {
long GetCLRMetaHostPolicy(ICLRMetaHostPolicy **);
long GetCLRMetaHost(ICLRMetaHost **);
long GetMSCOREE(HINSTANCE__ **);
extern unsigned short g_versionDir[];
} }
long __fastcall GetCLRRuntimeInfoHelper(ICLRRuntimeInfo **ppInfo, const unsigned short *version,
                                        IStream *stream, unsigned short *file, unsigned long *size,
                                        unsigned short *versionDir, unsigned long *versionDirLen);

// Looks the runtime info up through the meta host policy; on failure it tries
// the requested-runtime path and falls back to mscoree.
namespace LegacyActivationShim { namespace Util {
long __fastcall GetCLRRuntimeInfoHelper(ICLRRuntimeInfo **ppInfo, const unsigned short *version,
                                        IStream *stream, unsigned short *file, unsigned long *size,
                                        unsigned short *versionDir, unsigned long *versionDirLen)
{
    ICLRMetaHostPolicy *policy = 0;
    ICLRRuntimeInfo *info = 0;
    unsigned long length = 0;
    long hr = GetCLRMetaHostPolicy(&policy);
    if (hr < 0)
        return hr;
    hr = policy->GetRequestedRuntime(0x40, 0, 0, 0, 0, versionDir, versionDirLen, &info, IID_ICLRRuntimeInfo, ppInfo);
    if (hr != 0) {
        unsigned short buffer[0x100];
        unsigned long capacity = 0x100;
        wcscpy_s(buffer, capacity, g_versionDir);
        hr = policy->GetRequestedRuntime(0x48, 0, 0, buffer, &capacity, versionDir, versionDirLen, &info,
                                         IID_ICLRRuntimeInfo, ppInfo);
        if (hr == 0) {
            RuntimeInfoHolder holder = { 0 };
            hr = GetMSCOREE((HINSTANCE__ **)&holder);
            if (hr >= 0) {
                RuntimeRelease release;
                release.Init(holder.runtime, capacity);
                hr = release.field_4;
                if (hr >= 0) {
                    hr = ((long (__stdcall *)(unsigned long, unsigned long *, unsigned short *, unsigned long,
                                              unsigned long *, unsigned short *, unsigned short *))release.field_8)(
                        capacity, &length, versionDir, capacity, &capacity, buffer, buffer);
                    if (hr >= 0) {
                        ICLRMetaHost *host = 0;
                        hr = GetCLRMetaHost(&host);
                        if (hr >= 0) {
                            hr = host->GetRuntime(buffer, IID_ICLRRuntimeInfo, (void **)ppInfo);
                            if (hr == 0 && file) {
                                wcsncpy_s(file, *size, buffer, length);
                                *size = length;
                            }
                        }
                    }
                }
                release.Release();
            }
        }
    }
    if ((unsigned)info & 3) {
        // meta host fallback
    }
    return hr;
}
} }
