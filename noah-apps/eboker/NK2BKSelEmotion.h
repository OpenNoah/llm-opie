#ifndef NK2BKSELEMOTION_H
#define NK2BKSELEMOTION_H

#include <nmqdialog.h>

class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;
class NK2SelEmotion;

// 插入表情: two pages of small pictures. The editor opens it only when its eighth child has the focus.
class NK2BKSelEmotion : public NMQDialog
{
    Q_OBJECT
public:
    NK2BKSelEmotion(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~NK2BKSelEmotion();

signals:
    void selected(const QString &file);

private slots:
    void to_selected(const QString &file);
    void toBackPg();
    void toNextPg();

private:
    NK2SelEmotion *m_table;
    QWidget *m_bar;
    QLabel *m_page;
    QPushButton *m_backBtn;
    QPushButton *m_nextBtn;
    QHBoxLayout *m_barLayout;
    QVBoxLayout *m_layout;
    unsigned int m_pages;
    unsigned int m_curPage;
};

#endif
