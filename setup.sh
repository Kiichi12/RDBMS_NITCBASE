#!/bin/bash
set -e  # Exit on any error

DIR="./NITCbase"

# Optional: Uncomment below to prevent re-running if already exists
# if [ -d "$DIR" ] && [ "$(ls -A $DIR)" ]; then
#   echo "ERROR: $DIR already exists and is not empty. Remove it to reinstall."
#   exit 1
# fi

mkdir -p "$DIR"
cd "$DIR"

echo "Downloading NITCbase packages..."
wget https://github.com/Nitcbase/nitcbase/archive/master.tar.gz -O nitcbase.tar.gz
wget https://github.com/Nitcbase/xfs-interface/archive/master.tar.gz -O xfs-interface.tar.gz

echo "Extracting..."
tar -xvzf nitcbase.tar.gz
tar -xvzf xfs-interface.tar.gz
rm nitcbase.tar.gz xfs-interface.tar.gz

mv nitcbase-master mynitcbase
mv xfs-interface-master XFS_Interface

echo "Building XFS_Interface..."
(cd XFS_Interface && make)

echo "Creating directory structure..."
mkdir -p Disk
mkdir -p Files/Batch_Execution_Files
mkdir -p Files/Input_Files
mkdir -p Files/Output_Files

echo "✅ NITCbase setup complete."
