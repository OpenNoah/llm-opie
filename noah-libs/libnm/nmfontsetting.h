/*
 * NMFontSetting -- font chooser dialog of the NoMobile settings (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QFrame (moc: signals SettingNoChange and
 * SettingChanged, six slots) with two tap buttons (font, size) that switch a QWidgetStack
 * between a font-type list and a size list (two NMRadiosView), and confirm/cancel buttons.
 *
 * RE: T_FONTINFO is not defined in the tree. Only its first four bytes are read by the
 * vendor: a type index (0..3) and a size index (0..5), both as unsigned shorts. It is
 * declared here with those two fields.
 */
#ifndef NM_FONT_SETTING_H
#define NM_FONT_SETTING_H

#include <qframe.h>

class NMTapButton;
class NMPushButton;
class NMRadiosView;
class QWidgetStack;

struct T_FONTINFO
{
    unsigned short type;    // 0..3 (font family)
    unsigned short size;    // 0..5 (point size index)
};

class NMFontSetting : public QFrame
{
    Q_OBJECT
public:
    NMFontSetting( const T_FONTINFO &info, QWidget *parent, const char *name, uint f );
    ~NMFontSetting();

signals:        // vendor moc order: SettingChanged is signal 0
    void SettingChanged( const T_FONTINFO & );
    void SettingNoChange();

public slots:   // vendor moc table: all six public (access 2)
    void slotProcTapTypeClicked();
    void slotProcTapSizeClicked();
    void slotProcTypeClicked( int );
    void slotProcSizeClicked( int );
    void slotProcConfirmClicked();
    void slotProcCancelClicked();

protected:
    void keyPressEvent( QKeyEvent * );

private:
    NMRadiosView *m_typeView;   // +0xbc
    NMRadiosView *m_sizeView;   // +0xc0
    QWidgetStack *m_stack;      // +0xc4
    NMTapButton *m_tapType;     // +0xc8
    NMTapButton *m_tapSize;     // +0xcc
    NMPushButton *m_confirm;    // +0xd0
    NMPushButton *m_cancel;     // +0xd4
    T_FONTINFO m_info;          // +0xd8: current selection
    T_FONTINFO m_saved;         // +0xdc: selection when the dialog opened
};

#endif // NM_FONT_SETTING_H
