#include "p2dpc.h"

extern "C" {
    __declspec(dllimport) void *__stdcall CoTaskMemAlloc(unsigned);
    __declspec(dllimport) void __stdcall CoTaskMemFree(void *);
    __declspec(dllimport) void *__stdcall InterlockedCompareExchange(void *, void *, void *);
}

#pragma pack(push, 1)
struct folder_encoder_details {
    struct EncodedData {
        int size;             // 0x0
        char field_4;
        const unsigned char *source;
        unsigned char flag9;  // 0x9
        void *decoded;        // 0xa
        bool __thiscall Decode();
    };
};
#pragma pack(pop)

// @ 0x1022cc90 exact
bool __thiscall folder_encoder_details::EncodedData::Decode()
{
    if (!decoded) {
        void *buf = CoTaskMemAlloc(size);
        if (buf) {
            const unsigned char *src = source;
            unsigned seed = 0xfff7fff;
            unsigned char *dst = (unsigned char *)buf;
            for (int i = 0; i < size; ++i) {
                *dst++ = *src++ ^ (unsigned char)seed;
                seed *= 0x3ffeffff;
            }
            if (InterlockedCompareExchange(&decoded, buf, 0))
                CoTaskMemFree(buf);
            else
                flag9 = 1;
        } else {
            return (bool)decoded;       // != 0 would compare with the null pointer's register
        }
    }
    return true;
}
