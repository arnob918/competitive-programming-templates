#!/usr/bin/env bash
# Runs ./a and ./brute on random input until their answers differ.
# ./gen takes the seed as its argument. The failing input is left in ./in.
for ((i = 1; ; i++)); do
	echo "$i"
	./gen "$i" > in
	diff <(./a < in) <(./brute < in) || break
done
