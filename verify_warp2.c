#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>

int main(void)
{
    float freq = 0.013f;

    /* Verify noise differs by seed (no warp) */
    fnl_state s1 = fnlCreateState(1337);
    s1.frequency = freq;
    s1.fractal_type = FNL_FRACTAL_NONE;
    float n1 = fnlGetNoise2D(&s1, 100.0f, 200.0f);

    fnl_state s2 = fnlCreateState(1338);
    s2.frequency = freq;
    s2.fractal_type = FNL_FRACTAL_NONE;
    float n2 = fnlGetNoise2D(&s2, 100.0f, 200.0f);

    printf("No-warp noise: seed 1337=%.9f  seed 1338=%.9f  differ=%s\n",
           n1, n2, n1 != n2 ? "YES" : "NO");

    /* With warp: warp should be identical, noise should differ */
    fnl_state sw1 = fnlCreateState(1337);
    sw1.frequency = freq;
    sw1.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
    sw1.domain_warp_amp = 30.0f;
    sw1.fractal_type = FNL_FRACTAL_NONE;

    float x1 = 100.0f, y1 = 200.0f;
    fnlDomainWarp2D(&sw1, &x1, &y1);
    float nw1 = fnlGetNoise2D(&sw1, x1, y1);

    fnl_state sw2 = fnlCreateState(1338);
    sw2.frequency = freq;
    sw2.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
    sw2.domain_warp_amp = 30.0f;
    sw2.fractal_type = FNL_FRACTAL_NONE;

    float x2 = 100.0f, y2 = 200.0f;
    fnlDomainWarp2D(&sw2, &x2, &y2);
    float nw2 = fnlGetNoise2D(&sw2, x2, y2);

    printf("Warped: warp delta=(%.9f, %.9f)\n", x1 - 100.0f, y1 - 200.0f);
    printf("  warp match: %s  (x: %.9f vs %.9f)\n",
           (x1 == x2 && y1 == y2) ? "PASS" : "FAIL", x1, x2);
    printf("  noise: seed 1337=%.9f  seed 1338=%.9f  differ=%s\n",
           nw1, nw2, nw1 != nw2 ? "YES" : "NO");

    return 0;
}
