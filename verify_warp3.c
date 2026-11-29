#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>

int main(void)
{
    float freq = 0.013f;
    float pts[][2] = {{0,0}, {100,200}, {50,75}, {13.37, 42.0}, {1.5, 2.5}};

    printf("=== Multi-point seed-difference check (no warp) ===\n");
    for (int i = 0; i < 5; i++) {
        fnl_state s1 = fnlCreateState(1337);
        s1.frequency = freq; s1.fractal_type = FNL_FRACTAL_NONE;
        float n1 = fnlGetNoise2D(&s1, pts[i][0], pts[i][1]);

        fnl_state s2 = fnlCreateState(1338);
        s2.frequency = freq; s2.fractal_type = FNL_FRACTAL_NONE;
        float n2 = fnlGetNoise2D(&s2, pts[i][0], pts[i][1]);

        printf("  (%.2f, %.2f): s1337=%.6f  s1338=%.6f  %s\n",
               pts[i][0], pts[i][1], n1, n2, n1 != n2 ? "DIFFER" : "same");
    }

    printf("\n=== Warp seed-independence (OpenSimplex2) ===\n");
    for (int i = 0; i < 5; i++) {
        fnl_state sw1 = fnlCreateState(1337);
        sw1.frequency = freq; sw1.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
        sw1.domain_warp_amp = 30.0f; sw1.fractal_type = FNL_FRACTAL_NONE;

        float x1 = pts[i][0], y1 = pts[i][1];
        fnlDomainWarp2D(&sw1, &x1, &y1);

        fnl_state sw2 = fnlCreateState(1338);
        sw2.frequency = freq; sw2.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
        sw2.domain_warp_amp = 30.0f; sw2.fractal_type = FNL_FRACTAL_NONE;

        float x2 = pts[i][0], y2 = pts[i][1];
        fnlDomainWarp2D(&sw2, &x2, &y2);

        printf("  (%.2f,%.2f): warp_s1337=(%.6f,%.6f) warp_s1338=(%.6f,%.6f) %s\n",
               pts[i][0], pts[i][1], x1, y1, x2, y2,
               (x1 == x2 && y1 == y2) ? "PASS" : "FAIL");
    }

    return 0;
}
