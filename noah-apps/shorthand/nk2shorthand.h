#ifndef NK2SHORTHAND_H
#define NK2SHORTHAND_H

#include <nmqwidget.h>

class QListView;
class QListViewItem;
class NK2ShortHandBrower;

extern QString PicPath;     // the program's pictures (nk2renfiledlg.cpp)

// The main window: the list of the files.
class NK2ShortHand : public NMQWidget
{
    Q_OBJECT
public:
    NK2ShortHand(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = false);
    ~NK2ShortHand();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

public slots:
    void newFile();
    void editFile();
    void browerFile(QListViewItem *item);
    void deleteFile();
    void addFile(QString &fileName);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initFileList();
    bool isEmptyList() const;

    QListView *m_pListView;
    NK2ShortHandBrower *m_pBrower;
};

#endif
