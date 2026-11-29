#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>
#include <math.h>

int main(void)
{
    printf("=== Domain Warp Seed Independence Verification (C) ===\n\n");

    float freq = 0.013f;
    float sx = 100.0f;
    float sy = 200.0f;

    /* --- Seed 1337 --- */
    fnl_state st = fnlCreateState(1337);
    st.frequency = freq;
    st.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
    st.domain_warp_amp = 30.0f;
    st.fractal_type = FNL_FRACTAL_NONE;

    float x1 = sx, y1 = sy;
    fnlDomainWarp2D(&st, &x1, &y1);
    float wx1 = x1 - sx, wy1 = y1 - sy;
    float noise1 = fnlGetNoise2D(&st, x1, y1);

    printf("Seed 1337:\n");
    printf("  original     (x=%.6f, y=%.6f)\n", sx, sy);
    printf("  warped       (x=%.9f, y=%.9f)\n", x1, y1);
    printf("  warp delta   (dx=%.9f, dy=%.9f)\n", wx1, wy1);
    printf("  noise        = %.9f\n", noise1);

    /* --- Seed 1338 --- */
    fnl_state st2 = fnlCreateState(1338);
    st2.frequency = freq;
    st2.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
    st2.domain_warp_amp = 30.0f;
    st2.fractal_type = FNL_FRACTAL_NONE;

    float x2 = sx, y2 = sy;
    fnlDomainWarp2D(&st2, &x2, &y2);
    float wx2 = x2 - sx, wy2 = y2 - sy;
    float noise2 = fnlGetNoise2D(&st2, x2, y2);

    printf("\nSeed 1338:\n");
    printf("  original     (x=%.6f, y=%.6f)\n", sx, sy);
    printf("  warped       (x=%.9f, y=%.9f)\n", x2, y2);
    printf("  warp delta   (dx=%.9f, dy=%.9f)\n", wx2, wy2);
    printf("  noise        = %.9f\n", noise2);

    /* --- Verification --- */
    int warp_match = (x1 == x2 && y1 == y2);
    printf("\n--- Verification ---\n");
    printf("  Warp coordinates match: %s\n", warp_match ? "PASS" : "FAIL");
    printf("  x-warp: %.9f vs %.9f  diff=%.9e\n", x1, x2, (double)(x1 - x2));
    printf("  y-warp: %.9f vs %.9f  diff=%.9e\n", y1, y2, (double)(y1 - y2));

    printf("\n--- Backward Compat ---\n");
    printf("  Seed 1337 noise: %.9f (warp seed = noise seed)\n", noise1);
    printf("  Seed 1338 noise: %.9f (warp seed=1337, noise seed=1338)\n", noise2);

    /* No-warp sanity */
    fnl_state st_nowarp = fnlCreateState(1338);
    st_nowarp.frequency = freq;
    st_nowarp.fractal_type = FNL_FRACTAL_NONE;
    float noise_nowarp = fnlGetNoise2D(&st_nowarp, sx, sy);
    printf("  Seed 1338 no-warp: %.9f\n", noise_nowarp);

    return warp_match ? 0 : 1;
}
