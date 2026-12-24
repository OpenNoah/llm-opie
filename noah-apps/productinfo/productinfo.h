#ifndef PRODUCTINFO_H
#define PRODUCTINFO_H

#include <qframe.h>

class NMSystemInfo;
class NMStorageInfo;
class NMTapButton;
class QWidgetStack;

// The window: two tabs at the left, the page at the right.
class ProductInfo : public QFrame
{
    Q_OBJECT
public:
    ProductInfo( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );

    static QString appName() { return QString::fromLatin1( "ProductInfo" ); }

protected:
    void keyReleaseEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );
    bool eventFilter( QObject *, QEvent * );

private slots:
    void goSystemInfo();
    void goStorageInfo();

private:
    // RE: empty, never called; the name is made up
    void initData();

    NMSystemInfo *m_systemInfo;
    NMStorageInfo *m_storageInfo;
    QWidgetStack *m_stack;
    NMTapButton *m_systemButton;
    NMTapButton *m_storageButton;
};

#endif // PRODUCTINFO_H
