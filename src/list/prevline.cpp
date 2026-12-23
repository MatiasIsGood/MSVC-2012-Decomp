// build: ltcg
// The listed source line before a given one. The thread keeps the list and the node of the last search.
struct SourceLine {
    volatile unsigned long line;
    SourceLine *next;
};

struct ThreadState {
    char field_0[0x987c];
    SourceLine *firstLine;      // 0x987c
    SourceLine *volatile curLine;        // 0x9880
};
__declspec(thread) ThreadState tls_0;

// @ 0x101ce850 forced headmerge L7#2 off
unsigned long LiGetPrevLine(unsigned long line)
{
    SourceLine *first = tls_0.firstLine;
    if (first->line == line)
        return first->line - 1;
    if (tls_0.curLine->line >= line)
        tls_0.curLine = tls_0.firstLine;
    while (tls_0.curLine->next->line < line)
        tls_0.curLine = tls_0.curLine->next;
    return tls_0.curLine->line;
}
