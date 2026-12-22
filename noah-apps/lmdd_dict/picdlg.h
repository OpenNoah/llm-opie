/*
 * picdlg.h: LmddPicDlg, the dialog that shows an entry's picture
 * (Illustration). It centres a picture smaller than the screen; the pen
 * drags a larger one.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef PICDLG_H
#define PICDLG_H

#include <qpixmap.h>
#include <qpoint.h>
#include <qcstring.h>
#include "nmqdialog.h"

class LmddPicDlg : public NMQDialog
{
    Q_OBJECT
public:
    /* The picture file is data (len bytes, from new[]); the dialog takes
       it over. */
    LmddPicDlg(const char *data, int len, QWidget *parent = 0, const char *name = 0,
               bool modal = FALSE, WFlags f = 0);
    ~LmddPicDlg();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);

private:
    void movePixmap(QPoint &pos);

    QPixmap m_pixmap;               /* +0xd4 */
    QPoint *m_pPress;               /* +0xe4 where the pen went down */
    QPoint *m_pOffset;              /* +0xe8 where the picture is drawn */
    QByteArray m_data;              /* +0xec the picture file */
};

#endif
