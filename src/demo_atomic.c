#include <stdio.h>
#include <stdlib.h>

#define N 1000000
#define BINS 10

int main(void) {
    int *data = (int *)malloc(N * sizeof(int));
    int hist[BINS] = {0};

    for (int i = 0; i < N; i++) {
        data[i] = i % BINS;
    }

    #pragma acc parallel loop copyin(data[0:N]) copy(hist[0:BINS])
    for (int i = 0; i < N; i++) {
        int bin = data[i];

        #pragma acc atomic update
        hist[bin]++;
    }

    for (int b = 0; b < BINS; b++) {
        printf("Bin %d: %d (expected %d)\n", b, hist[b], N / BINS);
    }

    free(data);
    return 0;
}
