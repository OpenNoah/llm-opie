/* NK2SearchFileDialog — skeleton bodies (round 8h). The vendor map
 * (C1 @0x450170 1548 B / start @0x44f96c 504 / run @0x44f6bc 688 /
 * getShortPathInfo @0x44e368 1988 / stop @0x44db90 132 / timerEvent
 * @0x44dd30 192 / D1 @0x451078 1432 / D0 @0x451dbc 244) is in the
 * header; the bodies land with the class round. */

#include "nk2searchfiledialog.h"
#include "nk2searchfiledialog.moc"

NK2SearchFileDialog::NK2SearchFileDialog(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE, 0x10)
{
    /* vendor C1 @0x450170: the QDialog(parent, name, TRUE, 0x10) base
     * via the [0x644EC0] stub (verified) + the 1548-B UI build
     * PENDING. */
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{
}

void NK2SearchFileDialog::start(const QStringList&, const QString&)
{
}

void NK2SearchFileDialog::run()
{
}

void NK2SearchFileDialog::stop()
{
}

void NK2SearchFileDialog::timerEvent(QTimerEvent*)
{
}