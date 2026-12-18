/*
 * NMAnimationDialog -- waiting dialog with an animated image and a text line (libnm.so.1).
 *
 * Reconstructed from the vendor binary. An NMPopupDialog (moc: slots show, adjustForm,
 * stepAnimation) that cycles frames "public/animation/waiting/<name>/<nn>.png" every
 * Interval milliseconds. The settings come from the "Local" config group, WaitingSet
 * (Name, Count, Interval, StrWidth). The state block (0x24 bytes) is at +0xac.
 *
 * Every function decoded from the vendor (2026-12-18); see nmanimationdialog.cpp. The dialog is
 * always modal, and the setTimer()/showAnimation() delay closes it.
 */
#ifndef NM_ANIMATION_DIALOG_H
#define NM_ANIMATION_DIALOG_H

#include "nmpopupdialog.h"
#include <qstring.h>

struct NMAnimationData;
class NMLabel;

class NMAnimationDialog : public NMPopupDialog
{
    Q_OBJECT
public:
    NMAnimationDialog( QWidget *parent, const char *name, bool modal, uint f );
    ~NMAnimationDialog();

    void setTimer( int );
    void resetStyle();
    void setImage( const QString & );
    void setText( const QString & );
    void showAnimation( const QString &, const QString &, int );

public slots:   // vendor moc table: show, adjustForm public; stepAnimation protected
    void show();
    virtual void adjustForm();

protected slots:
    void stepAnimation();

protected:
    void showEvent( QShowEvent * );
    void hideEvent( QHideEvent * );
    void focusOutEvent( QFocusEvent * );
    void focusInEvent( QFocusEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mousePressEvent( QMouseEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );
    bool eventFilter( QObject *, QEvent * );

private:
    void init();

    NMAnimationData *m_data;    // +0xac
};

#endif // NM_ANIMATION_DIALOG_H
