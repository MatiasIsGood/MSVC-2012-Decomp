// String-value comparison.

// Compares two strings of characters that are `size` bytes wide, stored with the low byte first: from the highest byte of
// each character down. A character of zeros ends both.
// @ 0x101e23b0 open 100% regalloc: this build keeps last + size over the outer loop, the original adds them each time
int RdrStrcmpValue(char *a, char *b, unsigned size)
{
    unsigned start = 0;
    char *last = a - 1;                              // before the character of a at `start`
    for (;; start += size, last += size) {
        unsigned i;
        for (i = size; i; i--)
            if (last[i] != (&last[i])[b - a])
                return (unsigned char)a[start + i - 1] > (unsigned char)b[start + i - 1] ? 1 : -1;
        int isEnd = 1;
        for (i = size; isEnd && i; i--)
            if (a[start + i - 1])
                isEnd = 0;
        if (isEnd)
            break;
    }
    return 0;
}
