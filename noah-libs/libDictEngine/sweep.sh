#!/bin/bash
# sweep.sh VENDOR OURS FDIFF [UNIT...]: strict fdiff of every function of functions.txt (or of
# the UNITs given: the file names without .c), exported and static ones alike, by address
# range: the vendor's from functions.txt, ours from OURS's symbol table. Prints the functions
# that differ ("<lines> <name> (<unit>)"), then per unit "identical / written / in the vendor".
# A function not written yet (or a static one still called static_<address> in functions.txt)
# is only counted. J: parallel jobs. nm and objdump: $TC prefix.
V=$1; O=$2; F=$3; shift 3; export V O F
here=$(cd "$(dirname "$0")" && pwd)
one() {     # start end name unit ourstart oursize
    s=$5; e=$(printf '%x' $((0x$5 + 0x$6)))
    d=$(FD_ADDR1="$1 $2" FD_ADDR2="$s $e" FD_STRICT=1 FD_DATA=1 bash "$F" "$V" "$O" "$3" 2>&1 | grep -c '^[<>]\|^MISSING\|^EMPTY')
    echo "$d $3 $4"
}
export -f one
u=" $* "
awk -v u="$u" 'NR==FNR {if (NF==4 && $3 ~ /[tT]/) {a[$4]=$1; z[$4]=$2; n[$4]++}; next}
    /^#/ || NF<4 {next} u !~ /[a-z]/ || index(u, " " $4 " ") {
    if (($3 in a) && n[$3]>1) print "DUP", $3 > "/dev/stderr";
    else if ($3 in a) print $1, $2, $3, $4, a[$3], z[$3]}' \
    <("${TC:-mipsel-linux-}nm" -S "$O") "$here/functions.txt" |
    xargs -P "${J:-8}" -L 1 bash -c 'one "$@"' _ | sort -n > /tmp/dictengine-sweep.$$
awk '$1 != 0 {print $1, $2, "(" $3 ")"}' /tmp/dictengine-sweep.$$
awk -v u="$u" 'NR==FNR {w[$3]++; if ($1==0) i[$3]++; next}
    /^#/ || NF<4 {next} u !~ /[a-z]/ || index(u, " " $4 " ") {if (!t[$4]++) o[++k]=$4}
    END {for (j=1; j<=k; j++) {x=o[j]; I+=i[x]; W+=w[x]; T+=t[x]; if (w[x]) printf "%s: %d / %d / %d\n", x, i[x], w[x], t[x]}
         printf "identical / written / total: %d / %d / %d\n", I, W, T}' /tmp/dictengine-sweep.$$ "$here/functions.txt"
rm -f /tmp/dictengine-sweep.$$
