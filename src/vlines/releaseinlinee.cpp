// Starts a line map afresh after an inlined function (vlines.obj).
struct tagFUNC;
struct tagLINERANGE {
    tagLINERANGE *next;             // 0x0
};

tagLINERANGE *LinVirtualToLineRange(unsigned long line);

struct LineRanges {
    tagLINERANGE *free;             // 0x11538
    tagLINERANGE *first;            // 0x1153c
    tagLINERANGE *current;          // 0x11540
    int field_c;                    // 0x11544
    unsigned long last;             // 0x11548
    unsigned short *filename;       // 0x1154c
    int field_18;
    int field_1c;                   // 0x11554
};
extern __declspec(thread) LineRanges tls_11538;

// @ 0x101977d0 forced 0,2,3,1
void LinReleaseInlineeLineNumber(tagFUNC *, unsigned long line, unsigned short *filename)
{
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (!range)
        tls_11538.free = 0;
    else
        range->next = 0;
    tls_11538.first = range;
    tls_11538.current = range;
    tls_11538.filename = filename;
    tls_11538.field_c = 1;
    tls_11538.last = line;
    tls_11538.field_1c = 0;
}
