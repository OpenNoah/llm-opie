/*
 * nmcommonwidget.h: the part of libNMCommonWidget that the dictionary apps
 * use. The library ships without a header: the classes follow the
 * library's own symbols and vtables (no class adds virtuals to its Qt base;
 * sizes from the vendor's operator new calls), the parameter and enumerator
 * names are ours.
 */
#ifndef NMCOMMONWIDGET_H
#define NMCOMMONWIDGET_H

#include <qwidget.h>
#include <qlistbox.h>
#include <nmgui.h>

/* Picture lookup in the library's embedded image table. */
QString Dict_qembed_findData(const char *name);

/* Button ids of the footer icon buttons (values as the vendor passes them;
   the library picks the button's pictures by id). */
enum E_ButtonFlag {
    BTN_EXAMPLE = 1, BTN_EXTEND = 8, BTN_SEEALSO = 11, BTN_COMPOUND = 14 /* names ours */
};
enum E_ButtonClickState { BTN_PRESSED, BTN_RELEASED };          /* names ours */

/* Main-function ids of NMMainfunWidget. */
enum E_MainfunFlag {
    MAINFUN_NEWWORD, MAINFUN_HISTORY, MAINFUN_SETTING, MAINFUN_ABOUT /* names ours */
};

/* Input line with a label and the input-method selector (164 bytes). */
class NMInputWidget : public QWidget
{
    Q_OBJECT
public:
    NMInputWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    void setLabelText(const QString &text);
    void setMaxLength(int len);
    void setDefInputMethods(unsigned short methods, unsigned short current);
    unsigned short getCurrentInputMethod();
    QString text();
    void clear();
    void setText(const QString &text);
private:
    char m_priv[164 - sizeof(QWidget)];
};

/* QListBox with item ids (200 bytes). */
class NMListBox : public QListBox
{
    Q_OBJECT
public:
    NMListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    void insertItem(int id, const QString &text, int index = -1);
    int ID(const QListBoxItem *item);
    void clear();
private:
    char m_priv[200 - sizeof(QListBox)];
};

/* Footer bar holding icon buttons (160 bytes). */
class NMWndFooter : public QWidget
{
    Q_OBJECT
public:
    NMWndFooter(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    void setAlignment(Qt::AlignmentFlags align);
    void addButton(QWidget *button);
private:
    char m_priv[160 - sizeof(QWidget)];
};

/* Three-state icon button (184 bytes). */
class NMIcon3Button : public QWidget
{
    Q_OBJECT
public:
    NMIcon3Button(QWidget *parent, E_ButtonFlag flag, const char *name = 0, WFlags f = 0);
private:
    char m_priv[184 - sizeof(QWidget)];
signals:
    void clicked(E_ButtonFlag, E_ButtonClickState);
};

/* The start screen's picture menu (240 bytes). */
class NMMainfunWidget : public QWidget
{
    Q_OBJECT
public:
    NMMainfunWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    void setFunction(E_MainfunFlag flag, int index, const QString &text,
                     const char *icon, const char *iconOn);
private:
    char m_priv[240 - sizeof(QWidget)];
signals:
    void clicked(int);
};

class NMMessageDialog
{
public:
    static int information(QWidget *parent, const QString &text, int a, int b, int c);
};

#endif
