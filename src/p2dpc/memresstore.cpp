// Emit memory resource reads and the opening of a store.
class Tuple;

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void __thiscall Append(T v);
    };

    char pad_00[0x18];
    TextBuffer text;    // 0x18
    char pad_19[0xc7];
    char *resourceName; // 0xe0
    char pad_e4[0x0c];
    int useBufferCall;  // 0xf0

protected:
    void GenOffset(Tuple *t, unsigned int off);
    void GenMemResourceLoad(Tuple *t, unsigned int off, int isTagged);
    void GenMemResourceStoreStart(Tuple *t, unsigned int off, int isTagged);
};

// Keep the opening parenthesis in each branch so c2 delays caching &text until resourceName.
// @ 0x10231380 exact
void DPCCodeEmitter::GenMemResourceLoad(Tuple *t, unsigned off, int isTagged)
{
    if (t) {
        if (useBufferCall) {
            text.Append<char *>((char *)"LOAD_FROM_BUFFER");
            text.Append<char *>((char *)"(");
        } else {
            text.Append<char *>((char *)"LOAD_WITH_SUBSCRIPT_OP");
            text.Append<char *>((char *)"(");
        }
    }
    text.Append<char *>(resourceName);
    if (isTagged)
        text.Append<char *>((char *)"_tag");
    if (t) {
        text.Append<char *>((char *)", ");
        GenOffset(t, off);
        text.Append<char *>((char *)")");
    }
}

// @ 0x10231510 exact
void DPCCodeEmitter::GenMemResourceStoreStart(Tuple *t, unsigned int off, int isTagged)
{
    if (t) {
        if (useBufferCall) {
            text.Append<char *>((char *)"STORE_TO_BUFFER");
            text.Append<char *>((char *)"(");
        } else {
            text.Append<char *>((char *)"STORE_WITH_SUBSCRIPT_OP");
            text.Append<char *>((char *)"(");
        }
    }
    text.Append<char *>(resourceName);
    if (isTagged)
        text.Append<char *>((char *)"_tag");
    if (t) {
        text.Append<char *>((char *)", ");
        GenOffset(t, off);
        text.Append<char *>((char *)", ");
    } else {
        text.Append<char *>((char *)"=");
        text.Append<char *>((char *)"(");
    }
}
