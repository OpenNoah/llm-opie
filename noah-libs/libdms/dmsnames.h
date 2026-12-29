// The names the formula code of 数学画板 (DMS) replaces, and what the user sees for them. Statics in the vendor's header
// too: each object file that sees it has its own copy and its own initialiser.
#ifndef DMSNAMES_H
#define DMSNAMES_H

#include <qstring.h>

// "noahv07" is missing in the vendor's list: "PI" stands in its place.
static const QString s_dmsNames[] = {
    "xiaoxu", "sign", "log10",
    "noahv1", "noahv2", "noahv3", "noahv4", "noahv5", "noahv6", "noahv7", "noahv8", "noahv9",
    "noahv01", "noahv02", "noahv03", "noahv04", "noahv05", "noahv06", "PI", "noahv08", "noahv09",
    "noahv001", "noahv002", "noahv003", "noahv004", "noahv005", "noahv006"
};

// What the user sees for them.
static const QString s_dmsShowNames[] = {
    "abs", "sgn", "lg",
    "α", "β", "γ", "δ", "ε", "ζ", "η", "θ", "ι", "κ", "λ", "μ", "ν", "ξ", "ο", "π",
    "ρ", "σ", "τ", "υ", "φ", "χ", "ψ", "ω"
};

#endif
