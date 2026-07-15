#!/bin/sh

# Check if exactly two arguments are provided
if [ $# -ne 2 ]
then 
	echo "Error: Two arguments are required."
	exit 1
fi

filesdir=$1
searchstr=$2

# Check if the first argument is a directory
if [ ! -d "$filesdir" ]
then
	echo "Error: $filesdir is not a directory."
	exit 1
fi

# Count the number of files
filecount=$(find "$filesdir" -type f | wc -l)

#Count the number of matching lines
matchcount=$(grep -r "$searchstr" "$filesdir" | wc -l)

#Print the requirwd output
echo "The number of files are $filecount and the number of matching lines are $matchcount" 
