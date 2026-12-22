// Prints the source lines that belong to a line of the listing.
// build: ltcg
struct SourceLine {
    unsigned long line;
    SourceLine *next;
};
struct ThreadState {
    char field_0[0x987c];
    SourceLine *firstLine;      // the listed lines in ascending order
    SourceLine *curLine;        // where the last lookup stopped
};
__declspec(thread) ThreadState tls_0;

void LiPrintRangeSrcLines(unsigned long, unsigned long);

// The listed line before `line`: 0x101ce850, still open in prevline.cpp. This does the same as the original with other
// instructions. What the caller below needs from it is that it leaves ecx alone, as the original does; the restart
// written with ?: does here, with an if it does not.
__declspec(noinline) unsigned long LiGetPrevLine(unsigned long line)
{
    if (tls_0.firstLine->line == line)
        return tls_0.firstLine->line - 1;
    // Start over when the last stop does not lie before the line.
    tls_0.curLine = tls_0.curLine->line >= line ? tls_0.firstLine : tls_0.curLine;
    while (tls_0.curLine->next->line < line)
        tls_0.curLine = tls_0.curLine->next;
    return tls_0.curLine->line;
}

// @ 0x101ceee0 forced frame align pad
void LiPrintAssocSrcLines(unsigned long line)
{
    if (tls_0.curLine && tls_0.firstLine)
        LiPrintRangeSrcLines(LiGetPrevLine(line) + 1, line);
}
