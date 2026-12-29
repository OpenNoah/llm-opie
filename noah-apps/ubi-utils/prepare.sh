#!/bin/bash
# prepare.sh DIR ARCHIVE : unpacks the public source in DIR and puts overlay/ over it (see README)
set -e
top=$(cd "$(dirname "$0")"; pwd)
dir=$1; archive=$2
sum=$(sed -n 's/^ *sha256 *//p' "$top"/README)
echo "$sum  $archive" | sha256sum -c --quiet -
rm -rf "$dir"; mkdir "$dir"
tar xjf "$archive" -C "$dir" --strip-components=1
cp -r "$top"/overlay/. "$dir"
