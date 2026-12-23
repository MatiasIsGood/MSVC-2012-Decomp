// ioin.obj: maps a file, or a slice of it, read-only.
extern "C" __declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *, unsigned long,
                                                            unsigned long, void *, unsigned long,
                                                            unsigned long, void *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) void *__stdcall CreateFileMappingW(void *, void *, unsigned long,
                                                                   unsigned long, unsigned long,
                                                                   const unsigned short *);
extern "C" __declspec(dllimport) void *__stdcall MapViewOfFile(void *, unsigned long, unsigned long,
                                                              unsigned long, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
void ilmap_error(unsigned short *, unsigned long);
extern int g_fRetryOnFileMapFailure;
extern int g_fLowMemForFileMapping;
extern int (*pfn_FreeOneMappedFile)();

// @ 0x100fbb50 open 83% regalloc: name/hFile/size registers and slots differ (orig ebx=name, hFile spilled at [ebp-8]); cold error/retry blocks are inline here (profile)
char *__fastcall FMapFile(unsigned short *name, unsigned *size, unsigned off, unsigned len)
{
    void *hFile;
    void *hMap;
    unsigned fsize;
    unsigned long high;
    char *view;

    hFile = CreateFileW(name, 0x80000000, 1, 0, 3, 0, 0);
    if (hFile == (void *)-1)
        ilmap_error(name, GetLastError());
    fsize = GetFileSize(hFile, &high);
    if (fsize == 0xffffffff) {
        CloseHandle(hFile);
        ilmap_error(name, GetLastError());
    }
    if (off + len >= fsize || len == 0)
        len = fsize - off;
    if (size)
        *size = len;
    if (len == 0) {
        CloseHandle(hFile);
        return (char *)1;
    }
    hMap = CreateFileMappingW(hFile, 0, 2, 0, 0, 0);
    if (hMap == 0) {
        CloseHandle(hFile);
        ilmap_error(name, GetLastError());
    }
    view = (char *)MapViewOfFile(hMap, 4, 0, off, len);
    if (view == 0 && pfn_FreeOneMappedFile && pfn_FreeOneMappedFile())
        view = (char *)MapViewOfFile(hMap, 4, 0, off, len);
    CloseHandle(hFile);
    CloseHandle(hMap);
    if (view == 0) {
        unsigned long err = GetLastError();
        if (g_fRetryOnFileMapFailure && (err == 8 || err == 0xe)) {
            if (err == 0xe)
                g_fLowMemForFileMapping = 1;
            return 0;
        }
        ilmap_error(name, err);
    }
    return view;
}
