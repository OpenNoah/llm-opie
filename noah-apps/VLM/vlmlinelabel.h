#ifndef VLMLINELABEL_H
#define VLMLINELABEL_H

#include <qlabel.h>

class QWidget;

/* vlmLineLabel: a plain coloured bar used as a separator, a QLabel
 * Vendor unit from 0x493b58; 228 bytes. */
class vlmLineLabel : public QLabel
{
    Q_OBJECT
public:
    ~vlmLineLabel();
    vlmLineLabel(int w, int h, QWidget* parent, char* name = 0, int color = 0);

private:

};

#endif /* VLMLINELABEL_H */
