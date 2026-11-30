#!/bin/sh
# The complete works of Shakespeare, Project Gutenberg etext #100 (World Library
# edition), as mirrored by MIT OpenCourseWare. Its notice allows personal use and
# non-commercial copies, so it is downloaded here, not committed.
set -eu
cd "$(dirname "$0")"
mkdir -p data
curl -sSfL -o data/shakespeare.txt.part https://ocw.mit.edu/ans7870/6/6.006/s08/lecturenotes/files/t8.shakespeare.txt
echo "c5601d266987ac885ca96522b1b4e439feb7eca39f0fe1111f7342b63b6468f3  data/shakespeare.txt.part" | shasum -a 256 -c - >/dev/null
mv data/shakespeare.txt.part data/shakespeare.txt
echo "fetched data/shakespeare.txt"
