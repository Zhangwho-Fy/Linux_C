#include <sys/select.h>
#include <iostream>

int main()
{
    printf("FD_SETSIZE: %d\n", FD_SETSIZE);
    return 0;
}
