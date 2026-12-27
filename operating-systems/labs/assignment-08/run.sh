#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"

question=${1:-}
if [ -z "$question" ]; then
    printf '1. MMU translation\n2. Address protection\n3. First/Best/Worst Fit\n4. Paging\n5. Fragmentation\n'
    read -r -p 'Enter question number (1-5): ' question
fi

case "$question" in
    1|2|3|4|5) ;;
    *) echo 'Use ./run.sh followed by a number from 1 to 5.'; exit 1 ;;
esac

gcc -std=c11 -Wall -Wextra -Wpedantic "q$question.c" -o "q$question"
exec "./q$question"
