struct tagILMAP {
    char *cursor;
    char read() {
        char ch = *cursor;
        ++cursor;
        return ch;
    }
};

__forceinline void readWord(tagILMAP *map, long *word)
{
    char *p = (char *)word;
    p[0] = map->read();
    p[1] = map->read();
    p[2] = map->read();
    p[3] = map->read();
}

// @ 0x1019f000 forced 0,2,3,1; reg low edx; prio low first; reg ch cl; speed off
void int64read(tagILMAP *map, long *low, long *high)
{
    char first = *map->cursor++;
    if (first == -128) {
        readWord(map, low);
        readWord(map, high);
    } else {
        *high = first < 0 ? -1 : 0;
        *low = first;
    }
}

// @ 0x10197950 forced 0,1,3,4,6,5/2; reg map edx; prio map first; reg prefix ebx; reg ch#2 cl; reg ch#3 ch; speed off
unsigned primtype_read(tagILMAP *map)
{
    unsigned char first = map->read();
    unsigned result;
    if (first & 0x80) {
        unsigned char second = map->read();
        unsigned prefix = first;
        if (prefix & 0x40) {
            unsigned char third = map->read();
            result = (((second & 0x7f) << 8) | (prefix & 0x7f)) << 8 | third;
        } else
            result = ((prefix & 0x7f) << 8) | second;
    } else {
        result = first;
    }
    return result;
}
