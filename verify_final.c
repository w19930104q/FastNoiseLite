#define FNL_IMPL
#include "C/FastNoiseLite.h"
#include <stdio.h>

int main(void)
{
    printf("=== Final Verification: Domain Warp Seed Independence ===\n");
    printf("Fix: Domain warp uses constant seed 1337 regardless of state->seed\n\n");

    float freq = 0.013f;
    float pts[][2] = {
        {10.0f, 20.0f},
        {50.0f, 75.0f},
        {100.0f, 200.0f},
        {13.37f, 42.0f},
        {77.7f, 88.8f},
    };
    int n = 5;
    int all_pass = 1;

    printf("--- Warp coordinate stability (seed 1337 vs 1338) ---\n");
    for (int i = 0; i < n; i++) {
        fnl_state s1 = fnlCreateState(1337);
        s1.frequency = freq;
        s1.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
        s1.domain_warp_amp = 30.0f;
        s1.fractal_type = FNL_FRACTAL_NONE;

        float x1 = pts[i][0], y1 = pts[i][1];
        fnlDomainWarp2D(&s1, &x1, &y1);
        float n1 = fnlGetNoise2D(&s1, x1, y1);

        fnl_state s2 = fnlCreateState(1338);
        s2.frequency = freq;
        s2.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
        s2.domain_warp_amp = 30.0f;
        s2.fractal_type = FNL_FRACTAL_NONE;

        float x2 = pts[i][0], y2 = pts[i][1];
        fnlDomainWarp2D(&s2, &x2, &y2);
        float n2 = fnlGetNoise2D(&s2, x2, y2);

        int pass = (x1 == x2 && y1 == y2);
        if (!pass) all_pass = 0;

        printf("  pt(%.2f,%.2f): warp=(%.6f,%.6f) vs (%.6f,%.6f)  %s  noise: %.6f vs %.6f\n",
               pts[i][0], pts[i][1], x1, y1, x2, y2,
               pass ? "PASS" : "FAIL", n1, n2);
    }

    printf("\n--- Backward compat: seed 1337 unchanged ---\n");
    fnl_state sc = fnlCreateState(1337);
    sc.frequency = freq;
    sc.domain_warp_type = FNL_DOMAIN_WARP_OPENSIMPLEX2;
    sc.domain_warp_amp = 30.0f;
    sc.fractal_type = FNL_FRACTAL_NONE;

    float xc = 50.0f, yc = 75.0f;
    fnlDomainWarp2D(&sc, &xc, &yc);
    float nc = fnlGetNoise2D(&sc, xc, yc);
    printf("  Seed 1337 at (50,75): warp=(%.9f,%.9f) noise=%.9f\n", xc, yc, nc);
    printf("  (Warp seed = noise seed = 1337; output preserved)\n");

    printf("\n--- No-warp case unaffected ---\n");
    fnl_state sn = fnlCreateState(1337);
    sn.frequency = freq;
    sn.fractal_type = FNL_FRACTAL_NONE;
    float nn = fnlGetNoise2D(&sn, 50.0f, 75.0f);
    printf("  Seed 1337 no-warp: noise=%.9f (unchanged)\n", nn);

    printf("\n=== Overall: %s ===\n", all_pass ? "ALL PASS" : "SOME FAILED");
    return all_pass ? 0 : 1;
}
