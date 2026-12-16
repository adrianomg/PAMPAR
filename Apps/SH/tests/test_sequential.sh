#!/usr/bin/env sh
set -eu

program=${1:?usage: test_sequential.sh <sequential-binary>}
test_directory=$(mktemp -d)
trap 'rm -rf "$test_directory"' EXIT HUP INT TERM

fixture="$test_directory/sh_50x50.txt"
expected_result=$(cat "$(dirname "$0")/expected_sequential_50x50.txt")

sh "$(dirname "$0")/generate_fixture.sh" "$fixture"

first_result=$($program "$fixture" 25 25 3 | sed -n '1p')
second_result=$($program "$fixture" 25 25 3 | sed -n '1p')

[ "$first_result" = "$second_result" ]
[ "$first_result" = "$expected_result" ]

expect_failure() {
    description=$1
    shift
    if "$@" >/dev/null 2>&1; then
        printf 'Expected %s to fail.\n' "$description" >&2
        exit 1
    fi
}

expect_failure 'an invalid reference window' "$program" "$fixture" 0 0 3
expect_failure 'a negative reference row' "$program" "$fixture" -1 25 3

# Coordinates near SIZE_MAX must not wrap around the window validation.
expect_failure 'an overflowing reference row' \
    "$program" "$fixture" 18446744073709551615 25 3
expect_failure 'an overflowing reference column' \
    "$program" "$fixture" 25 18446744073709551615 3

# Invalid input files must be rejected.
printf '2 2\n0 1 2\n' > "$test_directory/missing_samples.txt"
expect_failure 'input with missing samples' \
    "$program" "$test_directory/missing_samples.txt" 0 0 0

printf '1 1\n7 8\n' > "$test_directory/extra_samples.txt"
expect_failure 'input with extra samples' \
    "$program" "$test_directory/extra_samples.txt" 0 0 0

printf '1 1\n256\n' > "$test_directory/sample_too_large.txt"
expect_failure 'a sample above the grayscale range' \
    "$program" "$test_directory/sample_too_large.txt" 0 0 0

printf '1 1\n-1\n' > "$test_directory/sample_negative.txt"
expect_failure 'a sample below the grayscale range' \
    "$program" "$test_directory/sample_negative.txt" 0 0 0

printf '0 1\n' > "$test_directory/invalid_dimensions.txt"
expect_failure 'input with non-positive dimensions' \
    "$program" "$test_directory/invalid_dimensions.txt" 0 0 0

printf '%s\n' 'SH sequential fixture passed.'
