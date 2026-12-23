// error.obj: prints one compiler diagnostic (message code, severity, text).
// __cdecl message(int code, int severity, wchar_t *text, int length, char *arg).

extern "C" int __stdcall chkstk(unsigned);
extern int g_100194fc[];

int __cdecl format(wchar_t *buf, int size, const int *fmt, ...);
int __cdecl do_format(wchar_t *buf, int size, const wchar_t *fmt, int a, int b, char *text);
void __cdecl OutputToStdErr(const wchar_t *text);
void __cdecl LtcgReportMessage(int code, const wchar_t *text);
extern int Ltcg;

// @ 0x10193d90 open 17% partial: the 0x2468-frame entry, the 0x3e9 internal-code remap and the first format/OutputToStdErr tail are outlined; the TLS error-context lookup, the wcscpy_s/wcscat_s buffer assembly and do_format are not
void __cdecl message(int code, int severity, unsigned short *text, int length, char *arg)
{
    wchar_t buffer[0x121e];
    int isInternal = 0;
    if (code == 0x3e9) {
        isInternal = 1;
        code = 0x3e8;
    }
    buffer[0] = 0;
    if (severity == 0)
        format(buffer, 0x121e, g_100194fc, text);
    (void)length;
    (void)arg;
    if (isInternal || code == 0x7d0)
        LtcgReportMessage(code, buffer);
    else
        OutputToStdErr(buffer);
}
