#ifndef DMSPOPUPMENU_H
#define DMSPOPUPMENU_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qpoint.h>
#include <qpopupmenu.h>
#include <qstring.h>

class QWidget;

class DMSPopupMenu : public QPopupMenu
{
    Q_OBJECT
public:
    DMSPopupMenu(QWidget *, QPoint, int);
    DMSPopupMenu(QString, QString, QWidget *parent = 0);
    void emitPopup();
    void SetChildMenu(DMSPopupMenu *, int, int);
    void emitHighlight(int);
    // inline in the vendor's header, name ours
    QString menuText() { return m_272; }

public slots:
    void PopupMe();
    void PopupChild(int);

signals:
    void signalPopup(int);
    void signalPopupName(QString);

public:
    QPoint                  m_244;
    DMSPopupMenu *          m_252;
    int                     m_256;
    int                     m_260;
    int                     m_264;
    QString                 m_268;
    QString                 m_272;
};

#endif
