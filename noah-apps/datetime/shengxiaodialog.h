// The 12 animals of the years or the 12 signs of the zodiac, one page each.
#ifndef SHENGXIAODIALOG_H
#define SHENGXIAODIALOG_H

#include <nmqdialog.h>

class QHBoxLayout;
class QLabel;
class QTextView;
class QVBoxLayout;

class ShengXiaoDialog : public NMQDialog
{
    Q_OBJECT
public:
    ShengXiaoDialog( bool shengXiao, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE );
    ~ShengXiaoDialog();
    QImage GetButtonImage( WindowDecorationInterface::Button b, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button b );
    int GetButtonWidth( WindowDecorationInterface::Button b );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button b );

protected slots:
    void lastItem();
    void nextItem();

protected:
    void keyPressEvent( QKeyEvent *e );

private:
    void freshDisplay();

    bool m_shengXiao;
    int m_index;
    QLabel *m_picture;
    QLabel *m_note;
    QTextView *m_text;
    QHBoxLayout *m_topLayout;
    QVBoxLayout *m_layout;
};

#endif
