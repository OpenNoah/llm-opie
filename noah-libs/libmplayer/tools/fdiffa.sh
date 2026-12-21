#!/bin/bash
# fdiffa.sh FDIFF VENDOR VSTART VSTOP OURS OSTART OSTOP
# fdiff.sh's normalised strict diff (FD_STRICT=1 FD_DATA=1) on address ranges (hex) instead
# of symbols. FDIFF is the path of np1501/scripts/fdiff.sh; mipsdis.py is taken from beside it.
F=$1; shift
D=$(dirname "$F")/mipsdis.py
export MIPSDIS_STRICT=1 FD_STRICT=1 FD_DATA=1
# fdiff.sh's norm(), with mipsdis given a start and stop address
eval "$(sed -n '/^norm() {/,/^}/p' "$F" | sed 's|python3 \$D "\$1" "\$2"|python3 "'"$D"'" "$1" "$2" "$3"|')"
diff <(norm "$1" "$2" "$3") <(norm "$4" "$5" "$6") && echo IDENTICAL
