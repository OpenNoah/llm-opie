#ifndef PRESSLABEL_H
#define PRESSLABEL_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qframe.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qstring.h>
#include <string.h>

class QMouseEvent;
class QPushButton;
class QWidget;

class PressLabel : public QLabel
{
    Q_OBJECT
public:
    PressLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    PressLabel(const QString &, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    PressLabel(QWidget *, const QString &, QWidget *parent = 0, const char *name = 0,
               WFlags f = 0);
    virtual void mousePressEvent(QMouseEvent *);

signals:
    void clicked(QLabel *);
};

class PressLineEdit : public QLineEdit
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    PressLineEdit(QWidget *parent = 0, const char *name = 0);
    PressLineEdit(const QString &, QWidget *parent = 0, const char *name = 0);
    virtual void mousePressEvent(QMouseEvent *);

signals:
    void clicked();

public:
    bool                    m_204;
};

class ImeDigit : public QFrame
{
    Q_OBJECT
public:
    ImeDigit(int, int, QWidget *parent = 0, const char *name = 0);
    virtual ~ImeDigit();
    void initUI(int, int);

public slots:
    void enterFuhao0Clicked();
    void enterFuhao1Clicked();
    void enterFuhao2Clicked();
    void enterFuhao3Clicked();
    void enterFuhao4Clicked();
    void enterFuhao5Clicked();
    void enterFuhao6Clicked();
    void enterFuhao7Clicked();
    void enterFuhao8Clicked();
    void enterFuhao9Clicked();
    void enterFuhaoDotClicked();
    void enterFuhaoDelClicked();
    void enterFuhaoDecClicked();
    void enterFuhaoSpaceClicked();
    void EntercharClicked(char *);

signals:
    void ClickInputChar(char *);

public:
    QPushButton *           m_188;
    QPushButton *           m_192;
    QPushButton *           m_196;
    QPushButton *           m_200;
    QPushButton *           m_204;
    QPushButton *           m_208;
    QPushButton *           m_212;
    QPushButton *           m_216;
    QPushButton *           m_220;
    QPushButton *           m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
};

#endif
