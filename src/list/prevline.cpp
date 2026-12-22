// build: ltcg
// The listed source line before a given one. The thread keeps the list and the node of the last search.
struct SourceLine {
    unsigned long line;
    SourceLine *next;
};

struct ThreadState {
    char field_0[0x987c];
    SourceLine *firstLine;      // 0x987c
    SourceLine *curLine;        // 0x9880
};
__declspec(thread) ThreadState tls_0;

// @ 0x101ce850 open 79% regalloc: the original works through eax and edx alone and reads both list pointers again at each step; this build saves esi and keeps the current node in ecx
unsigned long LiGetPrevLine(unsigned long line)
{
    if (tls_0.firstLine->line == line)
        return tls_0.firstLine->line - 1;
    if (tls_0.curLine->line >= line)
        tls_0.curLine = tls_0.firstLine;
    while (tls_0.curLine->next->line < line)
        tls_0.curLine = tls_0.curLine->next;
    return tls_0.curLine->line;
}
