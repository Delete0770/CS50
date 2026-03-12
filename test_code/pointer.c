#include <stdio.h>

int switch(int &a, int &b);

int main(void)
{
    int k, l;      // is an epmty adress in memory.
    k = 0;      // stores the integer 0 in the empty memory.
    l = 1;

    int* pk, *pl;    // is a variable (pk) with an adress that points to nothing.
    pk = &k;    // lets the pointer ... of variable ... point to whatever k points to (pk)

    printf("%i comes after %i\n", k, l);
    switch(*k, *l)

    printf("%i comes after %i\n", k, l);
    return 0;
}

int switch(int *a, int *b)
{
    int p;
    p = &a;
    &a = &b;
    &b = &p;
    return;
}