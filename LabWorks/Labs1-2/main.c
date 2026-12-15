#include <stdio.h>

int jopa(int x)
{
    ++x;
}

int main()
{
    printf("%d", jopa(3));

    return 0;
}