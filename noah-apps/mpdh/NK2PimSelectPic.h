#ifndef NK2PIMSELECTPIC_H
#define NK2PIMSELECTPIC_H

#include <qstring.h>
#include <nmqdialog.h>
#include "cardtables.h"

class QGridLayout;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;
class PEScrollView;
class picPanelCell;

// Selects a picture: one of the supplied ones or a file.
class NK2PimSelectPic : public NMQDialog
{
    Q_OBJECT
public:
    NK2PimSelectPic(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2PimSelectPic();

private slots:
    void picClicked(const QString &file);
    void enterBtnClicked();
    void cancelBtnClicked();
    void scanfBtnClicked();

signals:
    void picSelected(const QString &file);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void creatPicSelectWidget();
    void addChildInContainer(QWidget *page);
    void addPicFile(QString &dir, QWidget *parent, QString &title);
    QString toNMFileBrowser(const QString &dir);

    PEScrollView *m_scroll;
    QWidget *m_page;
    picPanelCell *m_cell;
    QWidget *m_man;
    QWidget *m_woman;
    QWidget *m_other;
    QLabel *m_title;
    QGridLayout *m_grid;
    QVBoxLayout *m_pageLayout;
    QLabel *m_label;
    picPanelCell *m_preview;
    QPushButton *m_browse;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QVBoxLayout *m_right;
    QHBoxLayout *m_layout;
    QString m_file;
    int m_count;                // of the supplied pictures
};

#endif
