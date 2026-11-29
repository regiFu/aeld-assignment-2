#!/bin/bash

if [ $# -ne 2 ]
then
    echo "Error: Please enter <writefile> and <writestr> as the inputs for $0"
    exit 1
fi

writefile=$1
writestr=$2

# Extract the directory path from the writefile variable
path=$( dirname $writefile )


# Check if new path can be created
if ! mkdir -p $path 
then
    echo "Error: Couldn't create the directory $path"
    exit 1
fi

# Extract the basename from the path
filename=$( basename $writefile)

# Check if content can be write or overwriting into new file or exisiting file
if ! echo $writestr > $writefile
then
    echo "Error: Couldn't create or write or overwrite to $filename"
    exit 1
fi
