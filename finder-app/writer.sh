#!/bin/bash

# Check if both arguments are provided
if [ $# -lt 2 ]; then
    echo "Error: Two arguments required."
    echo "Usage: $0 <writefile> <writestr>"
    exit 1
fi

writefile="$1"
writestr="$2"

# Extract the directory path from writefile
writedir=$(dirname "$writefile")

# Create the directory path if it does not exist
if ! mkdir -p "$writedir"; then
    echo "Error: Could not create directory '$writedir'."
    exit 1
fi

# Write writestr to writefile, overwriting any existing file
if ! printf '%s\n' "$writestr" > "$writefile"; then
    echo "Error: Could not create or write to file '$writefile'."
    exit 1
fi

exit 0