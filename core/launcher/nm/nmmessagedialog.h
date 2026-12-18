/*
 * NMMessageDialog for bin/qpe: forwards to the reconstructed libnm header.
 *
 * This file used to be a placeholder reconstructed from export tables only.
 * Its sizeof was 168, but the vendor class is 184 (d at +168, the OK/cancel
 * key lists, m_keyHandled; vendor usbChange does `li a0,184` before
 * operator new). The libnm constructor therefore wrote 16 bytes past our
 * allocation. Found 2026-12-18 by the immediate-argument sweep
 * (np1501 scripts/refdiff.sh -i).
 */
#include "../../../noah-libs/libnm/nmmessagedialog.h"
