// The window of a question: its text and the buttons to all that belongs to it (libqview.so).
#ifndef CRUBRICWINDOW_H
#define CRUBRICWINDOW_H

#include <iostream>

#include "crubric.h"
#include "vmqdialog.h"

class CTextEdit;
class QHBox;
class VMQSkinButton;

class CRubricWindow : public VMQDialog
{
    Q_OBJECT
public:
    CRubricWindow(int number, QWidget *parent = 0, const char *name = 0);
    ~CRubricWindow();

    static bool verifypwd(QWidget *parent);
    static void clearTempDir(QString path);
    static QString getPhotoPath(QString &zip, QString &name);
    static void openFileInZip(QString &zip, QString &name, QString title, QWidget *parent);
    static void parseXML(const char *text, int size, CRubric *rubric);
    static void loadRubric(QString &zip, int offset, int size, CRubric *rubric, bool messages);
    static QString converRichText(QString &text, QString &zip);

signals:
    void signal_reloadData();

public slots:
    virtual void slot_piror();
    virtual void slot_next();
    virtual void slot_cue();
    virtual void slot_solution();
    virtual void slot_answer();
    virtual void slot_parse();
    virtual void slot_detail();
    virtual void slot_kinrubric();
    virtual void slot_option();
    virtual void slot_return();
    virtual void slot_zoomin();
    virtual void slot_zoomout();
    virtual void slot_reloadData();

protected:
    virtual void loadContent(QString &text);
    virtual void showButtons();
    virtual void showButtonBar();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    void initUI();

protected:
    VMQSkinButton *btnOption;   // 200
    VMQSkinButton *btnSolution; // 204
    VMQSkinButton *btnAnswer;   // 208
    VMQSkinButton *btnDetail;   // 212
    VMQSkinButton *btnKin;      // 216
    CTextEdit *view;            // 220
    CRubric *rubric;            // 224
    QHBox *buttonBar;           // 228
    int number;                 // 232
};

#endif
