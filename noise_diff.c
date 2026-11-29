#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>

int main(void)
{
    float freq = 0.013f;
    /* Test at raw coordinates (no warp) to confirm noise differs by seed */
    int diff_count = 0;
    for (int x = 0; x < 500; x += 37) {
        for (int y = 0; y < 500; y += 41) {
            fnl_state s1 = fnlCreateState(1337);
            s1.frequency = freq; s1.fractal_type = FNL_FRACTAL_NONE;
            float n1 = fnlGetNoise2D(&s1, (float)x, (float)y);

            fnl_state s2 = fnlCreateState(1338);
            s2.frequency = freq; s2.fractal_type = FNL_FRACTAL_NONE;
            float n2 = fnlGetNoise2D(&s2, (float)x, (float)y);

            if (n1 != n2) diff_count++;
        }
    }

    int total = (500/37 + 1) * (500/41 + 1);
    printf("No-warp noise: %d/%d points differ between seed 1337 and 1338\n",
           diff_count, total);

    /* Same with warp */
    diff_count = 0;
    for (int x = 0; x < 500; x += 37) {
        for (int y = 0; y < 500; y += 41) {
            fnl_state s1 = fnlCreateState(1337);
            s1.frequency = freq;
            s1.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
            s1.domain_warp_amp = 30.0f;
            s1.fractal_type = FNL_FRACTAL_NONE;
            float wx = (float)x, wy = (float)y;
            fnlDomainWarp2D(&s1, &wx, &wy);
            float n1 = fnlGetNoise2D(&s1, wx, wy);

            fnl_state s2 = fnlCreateState(1338);
            s2.frequency = freq;
            s2.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
            s2.domain_warp_amp = 30.0f;
            s2.fractal_type = FNL_FRACTAL_NONE;
            float wx2 = (float)x, wy2 = (float)y;
            fnlDomainWarp2D(&s2, &wx2, &wy2);
            float n2 = fnlGetNoise2D(&s2, wx2, wy2);

            if (n1 != n2) diff_count++;
        }
    }
    printf("Warped noise: %d/%d points differ between seed 1337 and 1338\n",
           diff_count, total);
    printf("(Noise values differ because noise uses seed; warp is same)\n");

    return 0;
}
