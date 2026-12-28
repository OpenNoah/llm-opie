#include "NFlash.h"

NFlashWordTransient::NFlashWordTransient(int index, Division *division) : NFlashWord(index, division)
{
}

NFlashWordTransient::~NFlashWordTransient()
{
}

bool NFlashWordTransient::inherits(const char *name) const
{
    return strcmp(name, "NFlashWordTransient") == 0 || strcmp(name, "Word") == 0 || NFlashWord::inherits(name);
}
