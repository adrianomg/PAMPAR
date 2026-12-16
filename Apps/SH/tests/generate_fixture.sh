#!/usr/bin/env sh
set -eu

output_path=${1:?usage: generate_fixture.sh <output-path>}

{
    printf '50 50\n'
    row=0
    while [ "$row" -lt 50 ]; do
        column=0
        while [ "$column" -lt 50 ]; do
            value=$(( (row * 17 + column * 31 + row * column) % 256 ))
            printf '%s ' "$value"
            column=$((column + 1))
        done
        printf '\n'
        row=$((row + 1))
    done
} > "$output_path"
