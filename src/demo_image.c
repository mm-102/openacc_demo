#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main(int argc, char **argv) {
    const char *input_path  = (argc > 1) ? argv[1] : "input.png";
    const char *output_path = (argc > 2) ? argv[2] : "output_gray.png";

    int width, height, orig_channels;
    const int channels = 3;
    unsigned char *rgb = stbi_load(input_path, &width, &height, &orig_channels, channels);
    if (!rgb) {
        fprintf(stderr, "Error: failed to load '%s' (%s)\n", input_path, stbi_failure_reason());
        return 1;
    }

    size_t num_pixels = (size_t)width * (size_t)height;
    size_t rgb_bytes  = num_pixels * channels;

    unsigned char *gray = (unsigned char *)malloc(num_pixels * sizeof(unsigned char));
    if (!gray) {
        fprintf(stderr, "Error: out of host memory\n");
        stbi_image_free(rgb);
        return 1;
    }

    #pragma acc parallel loop copyin(rgb[0:rgb_bytes]) copyout(gray[0:num_pixels])
    for (size_t i = 0; i < num_pixels; i++) {
        size_t idx = i * 3;
        float r = (float)rgb[idx + 0];
        float g = (float)rgb[idx + 1];
        float b = (float)rgb[idx + 2];

        float lum = 0.2126f * r + 0.7152f * g + 0.0722f * b;

        gray[i] = (unsigned char)(lum + 0.5f);
    }

    if (!stbi_write_png(output_path, width, height, 1, gray, width)) {
        fprintf(stderr, "Error: failed to write '%s'\n", output_path);
        free(gray);
        stbi_image_free(rgb);
        return 1;
    }

    printf("Converted '%s' (%dx%d, %d ch) -> '%s' (grayscale)\n",
           input_path, width, height, orig_channels, output_path);

    free(gray);
    stbi_image_free(rgb);
    return 0;
}
