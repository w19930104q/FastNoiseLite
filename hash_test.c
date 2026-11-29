#include <stdio.h>
int main() {
    int h1 = (1337 ^ 100 ^ 200) * 0x27d4eb2d;
    int h2 = (1338 ^ 100 ^ 200) * 0x27d4eb2d;
    printf("1337^100^200 = %d, hash=%d\n", 1337^100^200, h1);
    printf("1338^100^200 = %d, hash=%d\n", 1338^100^200, h2);
    printf("Differ: %s\n", h1 != h2 ? "YES" : "NO");
    return 0;
}
