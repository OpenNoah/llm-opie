// The tables every source of the 数学画板 (DMS) programs sees: the colours of new objects
// and the names the formula code replaces. The vendor's header defines them as statics, so
// each object file carries its own copy and its own initialiser (about 2.4 KB of code).
//
// Reconstructed from bin/dms.
#ifndef DMSPUBLIC_H
#define DMSPUBLIC_H

#include <qstring.h>
#include <qcolor.h>

#ifndef DMSPUBLIC_NO_COLORS      // some sources of libdms carry only the names
static QColor s_dmsColors[] = {
    Qt::blue, Qt::red, Qt::green, Qt::cyan, Qt::darkYellow,
    Qt::darkMagenta, Qt::darkGray, Qt::darkGreen, Qt::darkBlue, Qt::yellow
};
#endif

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
