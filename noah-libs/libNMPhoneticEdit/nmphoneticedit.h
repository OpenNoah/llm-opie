/*
 * nmphoneticedit.h: libNMPhoneticEdit, an input line for phonetics and its
 * on-screen keyboard (user: userdic). See nmphoneticedit.cpp.
 */
#ifndef NMPHONETICEDIT_H
#define NMPHONETICEDIT_H

#include <qwidget.h>
#include <qlineedit.h>

/*
 * The input line. It shows user-defined GBK characters; the dictionary stores
 * one byte 33..78 per sign (getText).
 */
class NMPhoneticInput : public QLineEdit
{
    Q_OBJECT
public:
    NMPhoneticInput(QWidget *parent, const char *name = 0);
    ~NMPhoneticInput();
    void initContent(const char *phonetics);
    QString getText();
    void delChar(int pos);

public slots:
    void receiveMessage(int key);

signals:
    void loseFocus();
    void getFocus();

protected:
    bool event(QEvent *e);

private:
    QString m_text;         /* the text while a sign is inserted */
    char m_phonetics[256];  /* initContent and delChar only */
};

/* The vendor's compiler treated position() as free of side effects (visible in
 * the code of its callers). How the vendor's source said so is not known. */
#ifdef __GNUC__
#define NMPHONETIC_CONST    __attribute__((const))
#else
#define NMPHONETIC_CONST
#endif

/* The keyboard: a picture with 4 rows of 12 keys, numbered from 1. */
class NMPhoneDsp : public QWidget
{
    Q_OBJECT
public:
    NMPhoneDsp(QWidget *parent, const char *name = 0);
    ~NMPhoneDsp();
    QRect &getRect(int key);
    int position(int x, int y) NMPHONETIC_CONST;

signals:
    void sendMessage(int key);

protected:
    bool event(QEvent *e);
    void showEvent(QShowEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QRect m_rect;           /* the last getRect's */
    int m_lastKey;
    int m_key;              /* 0: none */
    bool m_bPressed;
};

#endif
