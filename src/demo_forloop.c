#include <stdio.h>
#include <stdlib.h>

#define N 10000000

int main(void) {
    float *x = (float *)malloc(N * sizeof(float));
    float *y = (float *)malloc(N * sizeof(float));
    float *z = (float *)malloc(N * sizeof(float));
    const float a = 2.5f;

    for (int i = 0; i < N; i++) {
        x[i] = 1.0f;
        y[i] = 2.0f;
    }

    #pragma acc parallel loop copyin(x[0:N], y[0:N]) copyout(z[0:N])
    for (int i = 0; i < N; i++) {
        z[i] = a * x[i] + y[i];
    }

    printf("z[0] = %.2f, z[N-1] = %.2f (expected 4.50)\n", z[0], z[N - 1]);

    free(x);
    free(y);
    free(z);
    return 0;
}
