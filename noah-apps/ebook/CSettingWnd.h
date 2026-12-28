/*
 * CSettingWnd.h: CSettingWnd, the settings of the reader: the two pages CSettingWnd_Read and
 * CSettingWnd_Font. It deletes itself; the settings are changed at the end.
 *
 * Reconstructed from the vendor binary (248 bytes); member names are ours.
 */
#ifndef CSETTINGWND_H
#define CSETTINGWND_H

#include <qstring.h>
#include <nmqwidget.h>
#include "commonfuncs.h"

class CImageButton;
class CSettingWnd_Font;
class CSettingWnd_Read;
class QButtonGroup;
class QPushButton;

typedef struct T_SettingPage {
    QWidget *wnd;
    CImageButton *button;
    int index;
} T_SettingPage;

class CSettingWnd : public NMQWidget
{
    Q_OBJECT
public:
    CSettingWnd(T_TextRead *read);
    ~CSettingWnd();
    int Unactivate();

signals:
    void SettingChanged(int);

protected:
    void InitReadSetting();
    void InitFontSetting();
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    void paintEvent(QPaintEvent *e);
    void focusOutEvent(QFocusEvent *e);

private slots:
    void btnOKClicked();
    void tbwMainCurrentChanged(QWidget *);
    void ReadClicked();
    void FontClicked();

private:
    T_ReadCfg *m_cfg;
    bool m_ok;
    int m_unusedD0;
    QButtonGroup *m_group;      /* the parent of the pages */
    QPushButton *m_btnOK;
    QPushButton *m_btnCancel;
    CSettingWnd_Font *m_font;
    CSettingWnd_Read *m_read;
    QString m_normal;           /* pictures of the page buttons */
    QString m_down;
    T_SettingPage *m_readPage;
    T_SettingPage *m_fontPage;
};

#endif
