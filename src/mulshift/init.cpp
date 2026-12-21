struct msnode {
    msnode *from;
    int field_4;
    __int64 value;
    int cost;
    int operation;
    msnode *next;
    int field_1c;
};
char *getmem(unsigned pool, unsigned size);
msnode *MsLookup(msnode **table, __int64 value);

// Makes the table of multiply-by-constant sequences and enters the ones every search starts from.
// @ 0x1004daf0 exact
msnode **MsInit()
{
    msnode **table = (msnode **)getmem(0, 511 * sizeof(msnode *));
    for (int i = 0; i < 511; i++)
        table[i] = 0;
    msnode *one = MsLookup(table, 1);
    one->from = one;
    one->operation = 0;
    one->cost = 0;
    msnode *n;
    n = MsLookup(table, -1);
    n->from = one;
    n->operation = 1;
    n->cost = 1;
    n = MsLookup(table, 2);
    n->from = one;
    n->operation = 8;
    n->cost = 1;
    n = MsLookup(table, 4);
    n->from = one;
    n->operation = 10;
    n->cost = 1;
    n = MsLookup(table, 8);
    n->from = one;
    n->operation = 12;
    n->cost = 1;
    n = MsLookup(table, 3);
    n->from = one;
    n->operation = 9;
    n->cost = 1;
    n = MsLookup(table, 5);
    n->from = one;
    n->operation = 11;
    n->cost = 1;
    n = MsLookup(table, 9);
    n->from = one;
    n->operation = 13;
    n->cost = 1;
    return table;
}
