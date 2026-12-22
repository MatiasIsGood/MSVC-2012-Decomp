// Error reporting policy: read from the registry on older versions of Windows.
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetVersion();
__declspec(dllimport) long __stdcall RegOpenKeyExW(unsigned, const unsigned short *, unsigned, unsigned, unsigned *);
__declspec(dllimport) long __stdcall RegQueryValueExW(unsigned, const unsigned short *, unsigned, unsigned *, unsigned char *, unsigned *);
__declspec(dllimport) long __stdcall RegCloseKey(unsigned);
}

extern int g_103fba44;                  // the error-reporting mode switch
extern unsigned short g_1003d3c0[];     // the registry key for the opt-in
extern unsigned short g_1003d418[];     // the opt-in value name

bool __fastcall ErrorReportingCheckOptIn();

// @ 0x10223c30 exact
bool __fastcall ErrorReportingDisabled()
{
    switch (g_103fba44) {
    case 1:
    case 2:
        return false;
    case 3:
        return !ErrorReportingCheckOptIn();
    default:
        return true;
    }
}

// @ 0x10223ba0 exact
bool __fastcall ErrorReportingCheckOptIn()
{
    unsigned char major = (unsigned char)GetVersion();
    if (major >= 6)
        return true;
    unsigned hkey;
    if (RegOpenKeyExW(0x80000001, g_1003d3c0, 0, 0x20019, &hkey) == 0) {
        unsigned size = 4;
        unsigned type, value;
        long r = RegQueryValueExW(hkey, g_1003d418, 0, &type, (unsigned char *)&value, &size);
        RegCloseKey(hkey);
        if (r == 0 && type == 4 && size == 4)
            return value == 1;
    }
    return false;
}
