#include <stdio.h>
#define PRIME_X 501125321
#define PRIME_Y 1136930381

static int hash2d(int seed, int x, int y) {
    int hash = seed ^ x ^ y;
    hash = (unsigned)hash * 0x27d4eb2du;
    return hash;
}
static int grad_idx(int seed, int x, int y) {
    int hash = hash2d(seed, x, y);
    hash ^= (unsigned)hash >> 15;
    hash &= 127 << 1;
    return hash;
}

int main() {
    int same = 0, diff = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int xp = i * PRIME_X;
            int yp = j * PRIME_Y;
            int g1 = grad_idx(1337, xp, yp);
            int g2 = grad_idx(1338, xp, yp);
            if (g1 == g2) same++; else diff++;
        }
    }
    printf("Gradient index: same=%d diff=%d\n", same, diff);
    return 0;
}
