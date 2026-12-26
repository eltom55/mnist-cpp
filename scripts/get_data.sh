#!/usr/bin/env bash
# Downloads the four MNIST files into data/ and checks them. Safe to run again.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p data
cd data

base=https://ossci-datasets.s3.amazonaws.com/mnist
while read -r sum name; do
    [ -f "$name" ] && { echo "have $name"; continue; }
    curl -fL --retry 3 -o "$name.gz" "$base/$name.gz"
    echo "$sum  $name.gz" | shasum -a 256 -c -
    gunzip "$name.gz"
done <<'FILES'
440fcabf73cc546fa21475e81ea370265605f56be210a4024d2ca8f203523609 train-images-idx3-ubyte
3552534a0a558bbed6aed32b30c495cca23d567ec52cac8be1a0730e8010255c train-labels-idx1-ubyte
8d422c7b0a1c1c79245a5bcf07fe86e33eeafee792b84584aec276f5a2dbc4e6 t10k-images-idx3-ubyte
f7ae60f92e00ec6debd23a6088c31dbd2371eca3ffa0defaefb259924204aec6 t10k-labels-idx1-ubyte
FILES
ls -l
