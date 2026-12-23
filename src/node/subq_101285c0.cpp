// Reads the next IL expression from the reader's buffer (node.obj).

struct tagILTREE;

struct TlsState {
    char field_0[0x23c];
    char *cur;              // 0x23c
    int remaining;          // 0x240
    char field_244[4];
    int available;          // 0x248
};

class ILReader {
public:
    char field_0[0x24];
    unsigned char field_24; // 0x24
private:
    tagILTREE *RdrReadNextILExpression();
};

extern __declspec(thread) TlsState tls_0;

// @ 0x101285c0 open 1% partial: TLS buffer bounds checks only; the IL expression decoding is not reconstructed
tagILTREE *ILReader::RdrReadNextILExpression()
{
    TlsState *state = &tls_0;
    char *p;

    if (state->available >= 0x38)
        return 0;
    if (state->remaining < 0x38)
        return 0;
    p = state->cur;
    state->cur = p + 0x38;
    state->remaining -= 0x38;
    if (this->field_24 == 0)
        return 0;
    return 0;
}


