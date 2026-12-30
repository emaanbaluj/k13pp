#!/bin/sh
# Feeds keys to the built program and checks what it prints.
# Usage: test_main.sh <path to program>

app="$1"
failures=0

# check <name> <keys> <expected output>
check() {
    if actual=$(printf '%s' "$2" | "$app") && [ "$actual" = "$3" ]; then
        echo "PASS  $1"
    else
        echo "FAIL  $1"
        echo "      expected: $3"
        echo "      actual:   $actual"
        failures=$((failures + 1))
    fi
}

# repeat <key> <count>
repeat() {
    printf "%${2}s" "" | tr ' ' "$1"
}

check "no input prints nothing" "" ""
check "+ turns the volume up" "+" "volume: 55"
check "= turns the volume up" "=" "volume: 55"
check "- turns the volume down" "-" "volume: 45"
check "m mutes" "m" "volume: 50 (muted)"
check "unknown key changes nothing" "x" "volume: 50"
check "whitespace is ignored" " +
 " "volume: 55"
check "a second m stays muted" "mm" "volume: 50 (muted)
volume: 50 (muted)"
check "volume up unmutes" "m+" "volume: 50 (muted)
volume: 55"
check "volume down unmutes" "m-" "volume: 50 (muted)
volume: 45"
check "unknown key stays muted" "mx" "volume: 50 (muted)
volume: 50 (muted)"
check "volume stops at max" "$(repeat + 12)" "$(for v in 55 60 65 70 75 80 85 90 95 100 100 100; do echo "volume: $v"; done)"
check "volume stops at min" "$(repeat - 12)" "$(for v in 45 40 35 30 25 20 15 10 5 0 0 0; do echo "volume: $v"; done)"

echo
echo "$failures failed"
[ "$failures" -eq 0 ]
