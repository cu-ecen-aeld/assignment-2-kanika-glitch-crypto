#!/bin/sh

# Check if both arguments are specified
if [ $# -ne 2 ]
 then
	echo "Error: Two arguments are required."
	echo "Usage: $0 <writefile> <writestr>"
	exit 1
fi
writefile=$1
writestr=$2

# Extract the directory path from the full file path
wdir=$(dirname "$writefile")

# Create the directory path if it doesn't exist
mkdir -p "$wdir"
if [ $? -ne 0 ]
then
	echo "Error: Failed to create directory path $wdir"
	exit 1
fi

# Write the string to the file, overwriting existing content
echo "$writestr" > "$writefile"
# Check if the file creation/write operation was successful
if [ $? -ne 0 ]
then
	echo "Error: failed to create or write to file $writefile"
	exit 1
fi

