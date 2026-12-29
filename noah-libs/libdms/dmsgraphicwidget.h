#ifndef DMSGRAPHICWIDGET_H
#define DMSGRAPHICWIDGET_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmstypes.h"
#include "nmqdialog.h"
#include <qdialog.h>
#include <qlist.h>
#include <qstring.h>

class DMSGraphic;
class DMSStatSpinBox;
class QCloseEvent;
class QLineEdit;
class QPaintEvent;
class QPushButton;
class QSpinBox;
class QWidget;

class DMSGraphicWidget : public QDialog
{
    Q_OBJECT
public:
    DMSGraphicWidget(QWidget *parent = 0);
    virtual void paintEvent(QPaintEvent *);
    virtual void closeEvent(QCloseEvent *);

private slots:
    void setData();

public:
    DMSGraphic *            m_168;
    QPushButton *           m_172;
};

#endif
