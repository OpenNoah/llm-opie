/*
 * wmtextview.h: WMTextView, a text view that leaves the keys for the page alone. Not used (vendor).
 *
 * Reconstructed from the vendor binary.
 */
#ifndef WMTEXTVIEW_H
#define WMTEXTVIEW_H

#include <qtextview.h>

class WMTextView : public QTextView
{
    Q_OBJECT
public:
    WMTextView(QWidget *parent = 0, const char *name = 0);
    ~WMTextView();

protected:
    bool event(QEvent *e);
};

#endif
