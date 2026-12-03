#!/usr/bin/env bash
set -e
g++ -std=c++20 -O2 -Wall sol.cpp -o stress-sol || exit 2
g++ -std=c++20 -O2 -Wall brute.cpp -o stress-brute || exit 2
g++ -std=c++20 -O2 -Wall gen.cpp -o stress-gen || exit 2

for ((i = 1; i <= 100; i++)); do
    ./stress-gen "$i" > stress.in || { echo "Generator failed at $i"; exit 2; }
    ./stress-sol < stress.in > stress.out || { echo "sol failed: $i"; exit 2; }
    ./stress-brute < stress.in > stress.ans || { echo "brute failed: $i"; exit 2; }
    if diff -u stress.ans stress.out; then
        continue
    else
        status=$?
        if ((status == 1)); then
            echo "Mismatch at seed $i: kept stress.in"
        else
            echo "Compare failed at $i"
        fi
        exit "$status"
    fi
done
echo "100 cases matched."
