#include "VRoundcornerLabel.h"

class VRoundcornerLabelPrivate
{
};

VRoundcornerLabel::VRoundcornerLabel(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), d(0)
{
    d = new VRoundcornerLabelPrivate;
}

// vendor: d is not deleted
VRoundcornerLabel::~VRoundcornerLabel()
{
}

void VRoundcornerLabel::paintEvent(QPaintEvent *)
{
}
