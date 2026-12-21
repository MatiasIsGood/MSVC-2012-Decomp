extern "C" __declspec(dllimport) int __cdecl isprint(int);
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void AppendStringLiteral(const char *);
    };
};

// @ 0x1022c040 forced frame align pad
void DPCCodeEmitter::TextBuffer::AppendStringLiteral(const char *s)
{
    unsigned char c;
    while ((c = *s) != 0) {
        if (isprint(c)) {
            if (c == '"' || c == '\\')
                Append('\\');
            Append(c);
        } else {
            switch (c) {
            case '\b': Append('\\'); Append('b'); break;
            case '\t': Append('\\'); Append('t'); break;
            case '\n': Append('\\'); Append('n'); break;
            case '\f': Append('\\'); Append('f'); break;
            case '\r': Append('\\'); Append('r'); break;
            default: Format("\\%03o", c); break;
            }
        }
        ++s;
    }
}
