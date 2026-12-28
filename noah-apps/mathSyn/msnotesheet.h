#ifndef MSNOTESHEET_H
#define MSNOTESHEET_H

#include <qwidget.h>
#include <qstring.h>

class MSButton;
class MSScrollView;
class QCloseEvent;

class MSNoteSheet : public QWidget
{
    Q_OBJECT
public:
    MSNoteSheet(QWidget *parent = 0, const char *name = 0);
    ~MSNoteSheet();
    virtual void closeEvent(QCloseEvent *);
    void saveSheetByName(QString);
    void loadSheetByName(QString);
    void setText(QString text) { m_strText = text; }
    int popupMenu(QString, QString, QString, QString);
    static MSNoteSheet *getNewSheet(QString, QWidget *);

public slots:
    void addHeight();
    void loadSheet(QString);
    void onBtnPen();
    void onBtnEraser();
    void onBtnClear();
    void newSheet();
    void onDrawArgChanged(int, int);

public:
    QWidget *m_pBar;
    MSScrollView *m_pView;
    MSButton *m_pHeightBtn;
    MSButton *m_pSaveBtn;
    MSButton *m_pRedBtn;
    MSButton *m_pEraserBtn;
    MSButton *m_pClearBtn;
    MSButton *m_pBlueBtn;
    QString m_strFile;
    QString m_strText;
};

#endif
