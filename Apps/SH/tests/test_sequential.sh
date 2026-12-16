#!/usr/bin/env sh
set -eu

program=${1:?usage: test_sequential.sh <sequential-binary>}
test_directory=$(mktemp -d)
trap 'rm -rf "$test_directory"' EXIT HUP INT TERM

fixture="$test_directory/sh_50x50.txt"
expected_result=$(cat "$(dirname "$0")/expected_sequential_50x50.txt")

"$(dirname "$0")/generate_fixture.sh" "$fixture"

first_result=$($program "$fixture" 25 25 3 | sed -n '1p')
second_result=$($program "$fixture" 25 25 3 | sed -n '1p')

[ "$first_result" = "$second_result" ]
[ "$first_result" = "$expected_result" ]

if $program "$fixture" 0 0 3 >/dev/null 2>&1; then
    printf '%s\n' 'Expected an invalid reference window to fail.' >&2
    exit 1
fi

printf '%s\n' 'SH sequential fixture passed.'
