#!/bin/bash
# prepare.sh DIR ARCHIVE : unpacks the public source in DIR and puts config and overlay/ over it (see README)
set -e
top=$(cd "$(dirname "$0")"; pwd)
dir=$1; archive=$2
sum=$(sed -n 's/^ *sha256 *//p' "$top"/README)
echo "$sum  $archive" | sha256sum -c --quiet -
rm -rf "$dir"; mkdir "$dir"
tar xjf "$archive" -C "$dir" --strip-components=1
cp -r "$top"/overlay/. "$dir"
cp "$top"/config "$dir"/.config
cd "$dir"
# Two rules that GNU make refuses since 3.82
sed -i "s|^config %config: scripts_basic.*|config: scripts_basic outputmakefile FORCE\n\t\$(Q)mkdir -p include\n\t\$(Q)\$(MAKE) \$(build)=scripts/kconfig \$@\n\n%config: scripts_basic outputmakefile FORCE|; s|^/ %/: prepare|%/: prepare|" Makefile
