#include "vlputensil.h"
#include "nk2pub.h"

/* The bench: every piece of apparatus, the selected one, and the kind the
 * next tap creates. */
VLPUtensil*       g_pSelectedOne;
QList<VLPUtensil> g_utensilList;
UTENSIL_TYPE      g_tCreateType;
