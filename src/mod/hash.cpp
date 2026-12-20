// mod.obj: the hash of a module's name, narrow or wide.
//
// Nine bits of the hash move up at each character, the bits 14 to 23 come back to mix with them, and a character
// goes in as itself. The result is never 0 for a name: the first character stands in then.

// @ 0x101183e0 forced 0,2,3,4,6,7,1,5; speed on
unsigned long __fastcall ModHashName(const char *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    char first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}

// @ 0x100ff890 forced 0,2,3,4,6,7,1,5
unsigned long __fastcall ModHashFileName(unsigned short *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    unsigned short first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}
