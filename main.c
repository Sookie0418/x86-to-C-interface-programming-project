#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

extern void imgCvtGrayIntToDouble(const uint8_t *input, double *output, size_t n);

static double now_ms(void) {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}

int main(int argc, char **argv) {
    int height, width;
    int random_mode = (argc > 3 && argv[1][0] == 'r');

    if (random_mode) {
        height = atoi(argv[2]);
        width  = atoi(argv[3]);
    } else {
        printf("Enter height and width: ");
        scanf("%d %d", &height, &width);
    }

    size_t n = (size_t)height * (size_t)width;
    uint8_t *input  = malloc(n * sizeof(uint8_t));
    double  *output = malloc(n * sizeof(double));

    if (random_mode) {
        srand(12345); // seed so results are reproducible
        for (size_t i = 0; i < n; i++) input[i] = (uint8_t)(rand() % 256);
    } else {
        printf("Enter %zu pixel values:\n", n);
        for (size_t i = 0; i < n; i++) {
            int v;
            scanf("%d", &v);
            input[i] = (uint8_t)v;
        }
    }

    const int RUNS = 30;
    double total = 0.0;
    for (int r = 0; r < RUNS; r++) {
        double t0 = now_ms();
        imgCvtGrayIntToDouble(input, output, n);
        double t1 = now_ms();
        total += (t1 - t0);
    }
    double avg = total / RUNS;
    printf("\nAverage over %d runs: %.6f ms (%.4f ms/pixel)\n", RUNS, avg, avg / n);

    // Correctness check as required by the spec
    int ok = 1;
    for (size_t i = 0; i < n; i++) {
        if (output[i] != (double)input[i] / 255.0) { ok = 0; break; }
    }
    printf("Correctness check: %s\n\n", ok ? "PASS" : "FAIL");

    // Only print the grid in manual mode so we don't spam the console
    if (!random_mode) {
        printf("Output:\n");
        for (int r = 0; r < height; r++) {
            for (int c = 0; c < width; c++) {
                printf("%.4f ", output[r * width + c]);
            }
            printf("\n");
        }
    }

    free(input);
    free(output);
    return 0;
}