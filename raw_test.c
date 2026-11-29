#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>

int main(void)
{
    fnl_state s1 = fnlCreateState(1337);
    fnl_state s2 = fnlCreateState(1338);

    /* Simple noise at a few raw coordinates */
    float pts[][2] = {{1.1f, 2.2f}, {3.3f, 4.4f}, {100.0f, 200.0f}};
    for (int i = 0; i < 3; i++) {
        float n1 = _fnlGenNoiseSingle2D(&s1, 1337, pts[i][0], pts[i][1]);
        float n2 = _fnlGenNoiseSingle2D(&s2, 1338, pts[i][0], pts[i][1]);
        printf("(%.1f,%.1f): n(1337)=%.9f  n(1338)=%.9f  %s\n",
               pts[i][0], pts[i][1], n1, n2, n1 != n2 ? "DIFFER" : "same");
    }

    /* Test hash directly */
    printf("\nDirect hash test:\n");
    printf("hash2d(1337,0,0)=%d  hash2d(1338,0,0)=%d\n",
           _fnlHash2D(1337, 0, 0), _fnlHash2D(1338, 0, 0));

    return 0;
}
