# Histogram Similarity (SH)

The PAMPAR 2.0 sequential SH implementation compares local grayscale-image
histograms with a caller-selected reference window using the Bhattacharyya
distance.

## Input format

The input is a whitespace-separated text file:

```text
<height> <width>
<height * width grayscale samples in [0, 255]>
```

The implementation rejects missing samples, extra samples, and values outside
the grayscale range.

## Sequential usage

```bash
./sequential <input-file> <reference-row> <reference-column> <radius>
```

Reference coordinates are zero-based. The complete square window centered at
the reference coordinates must fit inside the image.

The program prints a deterministic result summary outside the timed region:

```text
RESULT valid_pixels=<n> checksum=<u64> min_score=<n> max_score=<n>
```

The checksum is the unsigned 64-bit sum of `score * (row * width + column +
1)` for every valid center, where `score` is the rounded integer score. This
makes it suitable for exact comparison with future parallel implementations.

## Verification

Run the deterministic 50x50 fixture with:

```bash
make test-sequential
```

The fixture is generated during the test, so the repository does not store a
large, repetitive image file.
