// Prints bytes as a quoted string in the listing, with escapes for the ones that do not print.
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
extern const char g_1001cb08[];
extern const char g_10028574[];
struct ThreadState {
    char field_0[0x98a0];
    int column;                     // 0x98a0
};
extern __declspec(thread) ThreadState tls_0;

extern const char g_10028578[];
extern const char g_1003ae7c[];
extern const char g_1003ae84[];
extern const char g_1003ae8c[];
extern "C" __declspec(dllimport) int __cdecl isprint(int c);
// @ 0x101f50a0 exact
void WvmMdPrintInitData(char *data, int count)
{
    int first = 1;
    int quoted = 0;
    tls_0.column = 0;
    LiPrint(g_1001cb08);
    LiSetColumn(8);
    tls_0.column += LiPrint(g_1003ae7c);
    LiSetColumn(16);
    while (count) {
        count--;
        if (tls_0.column > 0x48) {
            if (quoted) {
                tls_0.column += LiPrint(g_10028574, '"');
                quoted = 0;
            }
            tls_0.column = 0;
            LiPrint(g_1001cb08);
            LiSetColumn(8);
            tls_0.column += LiPrint(g_1003ae84);
            first = 1;
        }
        unsigned char c = *data++;
        if (!quoted) {
            if (!first)
                tls_0.column += LiPrint(g_10028578);
            tls_0.column += LiPrint(g_10028574, '"');
            quoted = 1;
        }
        if (isprint(c)) {
            if (c == '"' || c == '\\')
                tls_0.column += LiPrint(g_10028574, '\\');
            tls_0.column += LiPrint(g_10028574, c);
        } else {
            switch (c) {
            case '\b':
                tls_0.column += LiPrint(g_10028574, '\\');
                tls_0.column += LiPrint(g_10028574, 'b');
                break;
            case '\t':
                tls_0.column += LiPrint(g_10028574, '\\');
                tls_0.column += LiPrint(g_10028574, 't');
                break;
            case '\n':
                tls_0.column += LiPrint(g_10028574, '\\');
                tls_0.column += LiPrint(g_10028574, 'n');
                break;
            case '\f':
                tls_0.column += LiPrint(g_10028574, '\\');
                tls_0.column += LiPrint(g_10028574, 'f');
                break;
            case '\r':
                tls_0.column += LiPrint(g_10028574, '\\');
                tls_0.column += LiPrint(g_10028574, 'r');
                break;
            default:
                tls_0.column += LiPrint(g_1003ae8c, c);
            }
        }
        first = 0;
    }
    if (quoted)
        tls_0.column += LiPrint(g_10028574, '"');
}
