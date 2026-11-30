#include <stdio.h>
#include <stdlib.h>

#define N 1000000

int main(void) {
    double *a = (double *)malloc(N * sizeof(double));
    double *b = (double *)malloc(N * sizeof(double));

    for (int i = 0; i < N; i++) {
        a[i] = 1.0;
        b[i] = 2.0;
    }

    double sum = 0.0;

    #pragma acc parallel loop copyin(a[0:N], b[0:N]) reduction(+:sum)
    for (int i = 0; i < N; i++) {
        sum += a[i] * b[i];
    }

    printf("Dot product = %.2f (expected %.2f)\n", sum, 2.0 * N);

    free(a);
    free(b);
    return 0;
}
