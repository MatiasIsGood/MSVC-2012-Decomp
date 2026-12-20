enum _D3D_INCLUDE_TYPE;
namespace folder_encoder_details {
struct EncodedFileInfo {
    const char *__thiscall GetFileName();
    const void *__thiscall GetFileData(int *);
};
}
using folder_encoder_details::EncodedFileInfo;
extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);

struct IntrinsicsIncludeHandler {
    EncodedFileInfo *items;   // 0x4
    int count;                // 0x8
    virtual long __stdcall Open(_D3D_INCLUDE_TYPE, const char *, const void *, const void **, unsigned *);
};

// @ 0x10235380 exact
long __stdcall IntrinsicsIncludeHandler::Open(_D3D_INCLUDE_TYPE type, const char *name, const void *parent, const void **data, unsigned *size)
{
    for (int i = 0; i < count; ++i) {
        const char *fn = ((EncodedFileInfo *)((char *)items + i * 0x1c))->GetFileName();
        if (!fn) break;
        if (_strcmpi(fn, name) == 0) {
            int len;
            const void *p = ((EncodedFileInfo *)((char *)items + i * 0x1c))->GetFileData(&len);
            *data = p;
            if (p) {
                *size = (unsigned)len;
                return 0;
            }
            return 0x80004005;
        }
    }
    return 0x80004005;
}
