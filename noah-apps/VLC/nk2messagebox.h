#ifndef NK2MESSAGEBOX_H
#define NK2MESSAGEBOX_H

#include <qdialog.h>
#include <qstring.h>
#include <qwidget.h>
#include <qpixmap.h>
#include <qcolor.h>

#include <qlabel.h>   /* the container EMBEDS a QLabel by value */

class QPushButton;
struct Nk2BtnCont
{
    /* Qt's QMBData(QMessageBox*): iconLabel(parent, "icon"); its QSize buttonSize
     * default-constructs to (-1, -1). */
    Nk2BtnCont( QWidget* parent )
        : iconLabel( parent, "icon" ) {}

    int      count;         /* +0   */
    int      flag4;         /* +4 — zeroed by setIconPixmap */
    QLabel   iconLabel;     /* +8   embedded, objectName "icon" */
    int      specs[3];      /* +236 */
    int      defIndex;      /* +248 */
    int      escIndex;      /* +252 */
    QSize    buttonSize;    /* +256/+260 — Qt's QSize (-1, -1); resizeButtons writes (max sizeHint width >= 45, 22). A
     * QSize, not two ints: its inline ctor stores through its own `this`, so GCC keeps init's
     * CHECK_PTR(mbd) test as the vendor does */
    QPushButton* widgets[3]; /* +264 — Qt's QPushButton *pb[3] (the vendor
                               calls QPushButton::resize(const QSize&)) */
};

class NK2MessageBox : public QDialog
{
    Q_OBJECT
public:

    enum Icon {   /* Qt's QMessageBox::Icon values (NoIcon, Information,
                   * Warning, Critical) */
        NoIcon          = 0,
        IconInformation = 1,
        IconWarning     = 2,
        IconError       = 3
    };

    NK2MessageBox(const QString& caption, const QString& text, Icon icon,
                  int f0, int f1, int f2,
                  QWidget* parent = 0, const char* name = 0,
                  bool modal = true, uint wflags = 64);
    NK2MessageBox(QWidget* parent, const char* name = 0);

    ~NK2MessageBox();

    void setText(const QString&);
    void setIconPixmap(const QPixmap&);
    void setIcon(Icon);
    void setIcon(const QPixmap&);

    using QWidget::setIcon;

    void setButtonText(int, const QString&);
    int  indexOf(int) const;
    void setBackgroundColor(const QColor&);
    void setTextFormat(Qt::TextFormat);       /* uncalled; Qt's name */
    Qt::TextFormat textFormat() const;        /* uncalled; Qt's name */
    void setBackgroundPixmap(const QPixmap&);
    void resizeButtons();
    void adjustSize();                       /* Qt QWS body */
    static void setCloseTime(int);
    static int  s_iCloseTime;

    static bool message(const QString& caption, const QString& text,
                        const QString& button, QWidget* parent = 0,
                        const char* name = 0);
    static int  query(const QString& caption, const QString& text,
                      const QString& button, const QString& detail,
                      QWidget* parent = 0, const char* name = 0);

    static int  information(QWidget* parent, const QString& caption,
                            const QString& text, const QString& button = QString::null,
                            const QString& detail1 = QString::null,
                            const QString& detail2 = QString::null,
                            int sel1 = 0, int sel2 = -1);

    static int  warning(QWidget* parent, const QString& caption,
                        const QString& text, const QString& button = QString::null,
                        const QString& detail1 = QString::null,
                        const QString& detail2 = QString::null,
                        int sel1 = 0, int sel2 = -1);

    /* uncalled: the rest of Qt 2.3's QMessageBox API */
    static int  critical(QWidget* parent, const QString& caption,
                         const QString& text, const QString& button = QString::null,
                         const QString& detail1 = QString::null,
                         const QString& detail2 = QString::null,
                         int sel1 = 0, int sel2 = -1);
    static int  information(QWidget* parent, const QString& caption,
                            const QString& text,
                            int button0, int button1 = 0, int button2 = 0);
    static int  warning(QWidget* parent, const QString& caption,
                        const QString& text,
                        int button0, int button1, int button2 = 0);
    static int  critical(QWidget* parent, const QString& caption,
                         const QString& text,
                         int button0, int button1, int button2 = 0);
    static void about(QWidget* parent, const QString& caption,
                      const QString& text);
    Icon icon() const;
    const QPixmap* iconPixmap() const;
    QString buttonText(int button) const;
    QString text() const;
    void emptyHook();                        /* name ours */
    void styleChanged(QStyle&);

private slots:
    void buttonClicked();

protected:
    void keyPressEvent(class QKeyEvent*);
    void mousePressEvent(class QMouseEvent*);
    void resizeEvent(class QResizeEvent*);    /* Qt QWS body */

private:
    void init(int f0, int f1, int f2);
    static QPixmap standardIcon(Icon, Qt::GUIStyle);
    static void aboutQt(QWidget* parent, const QString& caption = QString::null); /* uncalled; Qt's name */

    QLabel*      m_textWidget;   /* vendor +168 — the text QLabel    */
    Nk2BtnCont*  m_buttons;      /* vendor +172 — the button container */
    int          m_w176;         /* vendor +176 — zeroed by init */
    int          m_w180;         /* vendor +180 — zeroed by init */
    bool m_b184;

    /* (the About-Qt string is a file static in nk2messagebox.cpp) */
};

#endif /* NK2MESSAGEBOX_H */