#ifndef NK2BKAMPIC_H
#define NK2BKAMPIC_H

#include <qwidget.h>
#include "NK2BKDefine.h"

class QLabel;
class QVBoxLayout;
class NKBButton;

// The picture of the writer.
class NK2BKAMPic : public QWidget
{
    Q_OBJECT
public:
    NK2BKAMPic(const QString &pic, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2BKAMPic();

    QString getAMPicDir();
    bool edited() const;
    void setEdited(bool edited);

public slots:
    void toShowAMPic();

private slots:
    void toSelectPic();
    void toDefaultPic();

private:
    QString toNMFileBrowser(const QString &dir);
    void showAMPic(const QString &file);

    bool m_edited;
    QLabel *m_title;
    QLabel *m_picture;
    NKBButton *m_changeBtn;
    NKBButton *m_defaultBtn;
    QVBoxLayout *m_layout;
    QLabel *m_loading;
    QString m_file;
};

#endif
