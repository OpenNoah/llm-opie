// The names of functions and Greek letters: as the formula parser wants them, and as they are written.
// Header-defined statics (every file that includes this header has its own copies); names ours.

#ifndef GDKCODES_H
#define GDKCODES_H

#include <qstring.h>

#define GDK_CODES 27

static const QString GDK_CODE[GDK_CODES] = {
    "xiaoxu", "sign", "log10", "noahv1", "noahv2", "noahv3", "noahv4", "noahv5", "noahv6",
    "noahv7", "noahv8", "noahv9", "noahv01", "noahv02", "noahv03", "noahv04", "noahv05", "noahv06",
    "PI", "noahv08", "noahv09", "noahv001", "noahv002", "noahv003", "noahv004", "noahv005", "noahv006"
};
static const QString GDK_CODE_TEXT[GDK_CODES] = {
    "abs", "sgn", "lg", "α", "β", "γ", "δ", "ε", "ζ",
    "η", "θ", "ι", "κ", "λ", "μ", "ν", "ξ", "ο",
    "π", "ρ", "σ", "τ", "υ", "φ", "χ", "ψ", "ω"
};

#endif
