#ifndef DMS_H
#define DMS_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <stdio.h>
#include <qstring.h>
#include <qwidget.h>

class DMathView;
class QCustomEvent;
class QEvent;
class QHBox;
class QPushButton;
class QResizeEvent;
class QShowEvent;
class QVBoxLayout;

class DMS : public QWidget
{
    Q_OBJECT
public:
    DMS(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMS();
    virtual void customEvent(QCustomEvent *);
    virtual bool event(QEvent *);

public slots:
    virtual void show();

public:
    virtual void showEvent(QShowEvent *);
    virtual void resizeEvent(QResizeEvent *);

public slots:
    virtual void polish();

public:
    void Play(char, int, int, int, int, const char *, unsigned int, unsigned int,
              int (*cb)(FILE*, unsigned char*, int));
    void initUI();
    int istmpFile(const char *);
    void setType(bool);

private slots:
    void clickedEditBt();
    void clickedPlayBt();
    void loadDMS();

public:
    QHBox *                 m_156;
    DMathView *             m_160;
    QVBoxLayout *           m_164;
    bool                    m_168;    // only written
    bool                    m_169;
    QPushButton *           m_172;
    QString                 m_176;
};

#endif
