#!/usr/bin/env bash
# Compiles every template on its own, then builds and runs every test with
# memory and overflow checks on. Runs a few jobs at once; set JOBS to change that.
set -euo pipefail
cd "$(dirname "$0")"

export CXX=${CXX:-g++}
export OUT
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT

run_one() {
    local template=$1 name log status=0
    name=$(basename "$template" .cpp)
    log="$OUT/$name.log"
    if [[ ! -f tests/$name.cpp ]]; then
        echo "FAIL  $template (no test)"
        return 1
    fi
    {
        $CXX -std=c++17 -Wall -Werror -fsyntax-only "$template" &&
            $CXX -std=c++17 -O1 -g -Wall -Werror -D_GLIBCXX_ASSERTIONS \
                -fsanitize=address,undefined -fno-sanitize-recover=all \
                "tests/$name.cpp" -o "$OUT/$name" &&
            timeout 60 "$OUT/$name"
    } > "$log" 2>&1 || status=$?
    if ((status == 0)); then
        echo "ok    $template"
    else
        echo "FAIL  $template (exit code $status; 124 means it took over 60 seconds)"
        head -n 20 "$log"
        return 1
    fi
}
export -f run_one

find graph strings math geometry data-structures -name '*.cpp' -print0 | sort -z |
    xargs -0 -P "${JOBS:-4}" -I{} bash -c 'run_one "$1"' _ {}
echo "All templates passed."
