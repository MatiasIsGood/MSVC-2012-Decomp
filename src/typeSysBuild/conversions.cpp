// build: ltcg /Oi /Zc:wchar_t-
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" __declspec(dllimport) int __cdecl wcstombs_s(unsigned *, char *, unsigned, const unsigned short *, unsigned);
struct _GUID;

// @ 0x101b3fa0 exact
extern "C" int __fastcall IsEqualGUID(const _GUID &a, const _GUID &b)
{
    int r = memcmp(&a, &b, 16);
    return r == 0;
}

// The linked specialization always passes the truncate sentinel.
template<unsigned N>
int __cdecl wcstombs_s(unsigned *converted, char (&buffer)[N], const unsigned short *src, unsigned)
{
    return wcstombs_s(converted, buffer, N, src, ~0u);
}

// @ 0x101a28e0 exact
template int __cdecl wcstombs_s(unsigned *, char (&)[1024], const unsigned short *, unsigned);
