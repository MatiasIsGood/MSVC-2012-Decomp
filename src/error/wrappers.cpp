// build: ltcg /Oi /Zc:wchar_t-
extern const int UTC_KNOWN_WARNINGS[631];

// @ 0x1012f7c0 forced 0,1,3,4,5,6,2,7,8
int __cdecl is_known_warning(int code)
{
    int low = 0;
    int high = sizeof(UTC_KNOWN_WARNINGS) / sizeof(int) - 1;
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
