#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    size_t height;
    size_t width;
    uint8_t *pixels;
} Image;

static void print_usage(const char *program) {
    fprintf(stderr,
            "Usage: %s <input-file> <reference-row> <reference-column> <radius>\n"
            "\n"
            "The input file must start with: <height> <width>. It must then contain "
            "exactly height * width grayscale samples in the range [0, 255].\n"
            "Reference coordinates are zero-based.\n",
            program);
}

static int parse_nonnegative_size(const char *text, const char *name, size_t *value) {
    char *end = NULL;
    unsigned long long parsed;

    if (text[0] == '-') {
        fprintf(stderr, "Invalid %s: %s\n", name, text);
        return 0;
    }

    errno = 0;
    parsed = strtoull(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || parsed > SIZE_MAX) {
        fprintf(stderr, "Invalid %s: %s\n", name, text);
        return 0;
    }

    *value = (size_t)parsed;
    return 1;
}

static int read_image(const char *path, Image *image) {
    FILE *input = NULL;
    long height;
    long width;
    size_t pixel_count;
    size_t index;
    int extra;

    image->height = 0;
    image->width = 0;
    image->pixels = NULL;

    input = fopen(path, "r");
    if (input == NULL) {
        perror(path);
        return 0;
    }

    if (fscanf(input, "%ld %ld", &height, &width) != 2 || height <= 0 || width <= 0) {
        fprintf(stderr, "Input must begin with positive height and width.\n");
        fclose(input);
        return 0;
    }

    if ((unsigned long)height > SIZE_MAX / (unsigned long)width) {
        fprintf(stderr, "Image dimensions are too large.\n");
        fclose(input);
        return 0;
    }
    pixel_count = (size_t)height * (size_t)width;

    image->pixels = malloc(pixel_count * sizeof(*image->pixels));
    if (image->pixels == NULL) {
        fprintf(stderr, "Unable to allocate image data.\n");
        fclose(input);
        return 0;
    }

    for (index = 0; index < pixel_count; ++index) {
        long sample;

        if (fscanf(input, "%ld", &sample) != 1) {
            fprintf(stderr, "Input ended before sample %zu of %zu.\n", index + 1, pixel_count);
            free(image->pixels);
            image->pixels = NULL;
            fclose(input);
            return 0;
        }
        if (sample < 0 || sample > 255) {
            fprintf(stderr, "Sample %zu is outside the grayscale range [0, 255].\n", index + 1);
            free(image->pixels);
            image->pixels = NULL;
            fclose(input);
            return 0;
        }
        image->pixels[index] = (uint8_t)sample;
    }

    extra = fgetc(input);
    while (extra != EOF && (extra == ' ' || extra == '\n' || extra == '\r' || extra == '\t')) {
        extra = fgetc(input);
    }
    if (extra != EOF) {
        fprintf(stderr, "Input contains more samples than declared by its dimensions.\n");
        free(image->pixels);
        image->pixels = NULL;
        fclose(input);
        return 0;
    }

    fclose(input);
    image->height = (size_t)height;
    image->width = (size_t)width;
    return 1;
}

static void histogram_at(const Image *image, size_t row, size_t column, size_t radius,
                         uint32_t histogram[256]) {
    size_t histogram_row;
    size_t histogram_column;

    for (histogram_row = 0; histogram_row < 256; ++histogram_row) {
        histogram[histogram_row] = 0;
    }

    for (histogram_row = row - radius; histogram_row <= row + radius; ++histogram_row) {
        for (histogram_column = column - radius; histogram_column <= column + radius;
             ++histogram_column) {
            ++histogram[image->pixels[histogram_row * image->width + histogram_column]];
        }
    }
}

static uint8_t bhattacharyya_score(const uint32_t reference[256], const uint32_t local[256],
                                   size_t window_area) {
    double coefficient = 0.0;
    size_t bin;
    double distance;
    long score;

    for (bin = 0; bin < 256; ++bin) {
        coefficient += sqrt((double)reference[bin] * (double)local[bin]);
    }
    coefficient /= (double)window_area;
    if (coefficient > 1.0) {
        coefficient = 1.0;
    }
    distance = sqrt(fmax(0.0, 1.0 - coefficient));
    score = lround(255.0 * distance);
    return (uint8_t)score;
}

int main(int argc, char **argv) {
    Image image;
    size_t reference_row;
    size_t reference_column;
    size_t radius;
    size_t window_side;
    size_t window_area;
    uint32_t reference_histogram[256];
    uint32_t local_histogram[256];
    uint64_t checksum = 0;
    size_t valid_pixels = 0;
    uint8_t min_score = UCHAR_MAX;
    uint8_t max_score = 0;
    size_t row;
    struct timespec start;
    struct timespec end;

    if (argc != 5) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (!parse_nonnegative_size(argv[2], "reference row", &reference_row) ||
        !parse_nonnegative_size(argv[3], "reference column", &reference_column) ||
        !parse_nonnegative_size(argv[4], "radius", &radius)) {
        return EXIT_FAILURE;
    }
    if (!read_image(argv[1], &image)) {
        return EXIT_FAILURE;
    }

    if (radius > (SIZE_MAX - 1) / 2 || image.height <= 2 * radius ||
        image.width <= 2 * radius || reference_row < radius || reference_column < radius ||
        reference_row > image.height - radius - 1 ||
        reference_column > image.width - radius - 1) {
        fprintf(stderr, "Reference window does not fit inside the image.\n");
        free(image.pixels);
        return EXIT_FAILURE;
    }

    window_side = 2 * radius + 1;
    window_area = window_side * window_side;
    histogram_at(&image, reference_row, reference_column, radius, reference_histogram);

    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        perror("clock_gettime");
        free(image.pixels);
        return EXIT_FAILURE;
    }
    for (row = radius; row < image.height - radius; ++row) {
        size_t column;

        for (column = radius; column < image.width - radius; ++column) {
            uint8_t score;
            uint64_t position = (uint64_t)(row * image.width + column + 1);

            histogram_at(&image, row, column, radius, local_histogram);
            score = bhattacharyya_score(reference_histogram, local_histogram, window_area);
            checksum += (uint64_t)score * position;
            if (score < min_score) {
                min_score = score;
            }
            if (score > max_score) {
                max_score = score;
            }
            ++valid_pixels;
        }
    }
    if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
        perror("clock_gettime");
        free(image.pixels);
        return EXIT_FAILURE;
    }

    printf("RESULT valid_pixels=%zu checksum=%" PRIu64 " min_score=%u max_score=%u\n",
           valid_pixels, checksum, min_score, max_score);
#ifdef ELAPSEDTIME
    printf("Execution time\t%.6f\n",
           (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1e9);
#endif

    free(image.pixels);
    return EXIT_SUCCESS;
}
