// build: ltcg /Ob1 /Zc:wchar_t-
struct tagILMAP { char *cur; };
struct warning_struct { short code, level; };
short shread(tagILMAP *);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const int UTC_KNOWN_WARNINGS[631];

// Keep the warning lookup visible so LTCG can pass its argument in ecx.
int __cdecl is_known_warning(int code)
{
    int low = 0, high = 630;
    while (high >= low) {
        int mid = (low + high) / 2;
        if (code < UTC_KNOWN_WARNINGS[mid])
            high = mid - 1;
        else if (code > UTC_KNOWN_WARNINGS[mid])
            low = mid + 1;
        else
            return 1;
    }
    return 0;
}

// @ 0x1012fda0 forced 0,1,2,3,4,5,6,9,7/8
int ReadWarningInfo(tagILMAP *map, warning_struct *out, int)
{
    int count = 1;
    while (count < 631) {
        out->code = shread(map);
        if (out->code == -1)
            return count;
        int code = out->code;
        if (code < 700)
            code += 700;
        if (is_known_warning(code)) {
            char level = *map->cur++;
            out->level = level;
            ++out;
            // Only accepted warnings consume a slot. Check the bound here so
            // skipping an unknown warning jumps straight to the next read.
            if (++count >= 631)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2pragma.c", 0xc5);
        } else {
            ++map->cur;
        }
    }
    return count;
}
