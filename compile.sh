# mkdir build
# cd build
# cmake ..
# cmake --build . --config Release

# cd ..
#cd .. && sudo cp build/libzippp.so /usr/local/lib/
#sudo ldconfig


#!/bin/bash

set -e

mkdir -p build

cd build

echo "--- Running CMake ---"
cmake ..

echo "--- Building project ---"

cmake --build . --config Release -- -j$(nproc)

cd ..

echo "--- Build Finished! ---"