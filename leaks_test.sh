#!/bin/bash

TEST_EXECUTABLE="./test_runner"


output=$(valgrind --tool=memcheck --leak-check=full --error-exitcode=1 "$TEST_EXECUTABLE" 2>&1)

result_line=$(echo "$output" | grep -o "Checks: [0-9]*, Failures: [0-9]*, Errors: [0-9]*")

if [ -z "$result_line" ]; then
    echo "Error: Could not find Check result line in output. Check if the program uses Check library correctly."
    echo "Full output:"
    echo "$output"
    exit 1
fi

read checks failures errors <<< $(echo "$result_line" | awk -F': |, ' '{print $2, $4, $6}')

passed=$((checks - failures - errors))
failed=$((failures + errors))

echo "Passed: $passed, Failed: $failed"

if [ "$failed" -gt 0 ]; then
    echo ""
    echo "Details of failed tests:"
    echo "$output"
fi
