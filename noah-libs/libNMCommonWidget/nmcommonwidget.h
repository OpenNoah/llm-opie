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

/* Button ids of the footer icon buttons. The library picks the pictures from
   a table indexed by id (normal, _clk, _gry: /pics/np1000/dict/dui_att_<x>.png);
   the names are ours, after those pictures. Id 24 falls back to id 0. */
enum E_ButtonFlag {
    BTN_SYNC = 0,               /* sync.png, users.png, lock.png */
    BTN_EXAMPLE = 1,            /* example */
    BTN_USAGE = 2,              /* usage */
    BTN_PHRASE = 3,             /* phrase */
    BTN_SENTENCE = 4,           /* sentence */
    BTN_DERIVATIVE = 5,         /* derivate */
    BTN_WORDROOT = 6,           /* wordroot */
    BTN_CLASSIFICATION = 7,     /* class */
    BTN_EXTEND = 8,             /* study (cedict: the extended entry) */
    BTN_PHONETIC = 9,           /* phonetic */
    BTN_BILINGUAL = 10,         /* bi_ling */
    BTN_SEEALSO = 11,           /* see */
    BTN_PICTURE = 12,           /* pic */
    BTN_BIGFONT = 13,           /* bigfont */
    BTN_COMPOUND = 14,          /* compound */
    BTN_SYNONYM = 15,           /* synonym */
    BTN_ANTONYM = 16,           /* antonym */
    BTN_DISCRIMINATION = 17,    /* discrimination */
    BTN_WORDBUILDING = 18,      /* wordbuilding */
    BTN_CHINESE = 19,           /* chinese */
    BTN_ENGLISH = 20,           /* english */
    BTN_COMPARE = 21,           /* compare */
    BTN_EXPLANATION = 22,       /* exp */
    BTN_IDIOM = 23              /* idom */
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
#ifdef NMCOMMONWIDGET_COMMONTEXT
    /* The library's public slots (nminputwidget.h): keep the current text /
       put the kept text back (modernchi's start window and word list call
       them). Only for apps that define the macro, as changeButtonFlag. */
    void setCommonText();
    void resetCommonText();
#endif
private:
    char m_priv[164 / 4 * sizeof(void *) - sizeof(QWidget)];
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
    char m_priv[200 / 4 * sizeof(void *) - sizeof(QListBox)];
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
    char m_priv[160 / 4 * sizeof(void *) - sizeof(QWidget)];
};

/* Three-state icon button (184 bytes). */
class NMIcon3Button : public QWidget
{
    Q_OBJECT
public:
    NMIcon3Button(QWidget *parent, E_ButtonFlag flag, const char *name = 0, WFlags f = 0);
#ifdef NMCOMMONWIDGET_CHANGEBUTTONFLAG
    /* Switch to another button's pictures (a public slot in the library; lmdd_dict's
       entry window calls it). Only for apps that define the macro: declared for all,
       it changed gcc's code in newecdic, ancientchi or newtech whichever other real
       members were declared with it (the declaration-count effect, notes 21). */
    void changeButtonFlag(E_ButtonFlag flag);
#endif
private:
    char m_priv[184 / 4 * sizeof(void *) - sizeof(QWidget)];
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
    char m_priv[240 / 4 * sizeof(void *) - sizeof(QWidget)];
signals:
    void clicked(int);
};

class NMMessageDialog
{
public:
    static void information(QWidget *parent, const QString &text, int a, int b, int c);
};

#endif
