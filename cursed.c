#include <stdio.h>
int main() {
    long addr = ((long)&main);
    printf("%e", *(double*)(&addr));

    printf("%d", *(long*) main);
    // ((int(*)())((long)&main))();

}
