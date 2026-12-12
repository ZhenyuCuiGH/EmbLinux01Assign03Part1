#!/bin/bash

# Check if both arguments are provided
if [ $# -lt 2 ]; then
    echo "Error: Two arguments required."
    echo "Usage: $0 <filesdir> <searchstr>"
    exit 1
fi

filesdir="$1"
searchstr="$2"

# Check if filesdir is a valid directory on the filesystem
if [ ! -d "$filesdir" ]; then
    echo "Error: '$filesdir' is not a valid directory on the filesystem."
    exit 1
fi

# Count total regular files in filesdir and all subdirectories
X=$(find "$filesdir" -type f | wc -l)

# Count total matching lines across all files in filesdir and subdirectories
Y=$(grep -r "$searchstr" "$filesdir" 2>/dev/null | wc -l)

echo "The number of files are ${X} and the number of matching lines are ${Y}"
exit 0