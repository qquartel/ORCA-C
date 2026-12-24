/*
 * Test long multiplication and array indexing across a bank boundary.
 */

#pragma memorymodel 1
#include <stdio.h>

struct entry { unsigned word[5]; };
static struct entry table[8191];

static unsigned long offset(unsigned i) {
        return (char *)&table[i] - (char *)table;
}

int main(void) {
        volatile unsigned i = 6553;
        volatile long s = -65537L;
        volatile unsigned long u = 0x8000FFFFUL;

        if (offset(0) != 0 || offset(6553) != 65530UL ||
            offset(6554) != 65540UL || offset(8190) != 81900UL)
                goto Fail;
        table[i++].word[0] = 1;
        table[i++].word[0] = 2;
        if (i != 6555 || table[6553].word[0] != 1 ||
            table[6554].word[0] != 2)
                goto Fail;
        /* Exercise carry from both the addition and the final shift. */
        i = 65535U;
        if (i * 3UL != 196605UL || i * 5UL != 327675UL ||
            i * 6UL != 393210UL || i * 9UL != 589815UL ||
            i-- * 10UL != 655350UL || i != 65534U)
                goto Fail;
        if (s * 3 != -196611L || s * 5 != -327685L ||
            s * 6 != -393222L || s * 9 != -589833L || s * 10 != -655370L)
                goto Fail;
        if (u * 3 != 0x8002FFFDUL || u * 5 != 0x8004FFFBUL ||
            u * 6 != 0x5FFFAUL || u * 9 != 0x8008FFF7UL ||
            u * 10 != 0x9FFF6UL || u * 16 != 0xFFFF0UL)
                goto Fail;

        printf ("Passed Conformance Test c89mul\n");
        return 0;

Fail:
        printf ("Failed Conformance Test c89mul\n");
        return 1;
}
