// Font, size and colour of the messages
#ifndef RTXFONTSELECTOR_H
#define RTXFONTSELECTOR_H

#include <qcombobox.h>
#include <qlabel.h>
#include <qstring.h>
#include <qwidget.h>

class RTXColorLabel;
class RTXColorPanel;

class RTXFontSelector : public QWidget
{
    Q_OBJECT
public:
    RTXFontSelector(QWidget *parent = 0, const char *name = 0);
    ~RTXFontSelector();

    void setFontName(QString name);
    void setFontSize(int size);
    void setFontColor(int color);
    void setBackgroundPixmap(const QPixmap &pm);

signals:
    void fontColorChanged(int color);
    void fontSizeChanged(int size);
    void fontNameChanged(QString name);

private slots:
    void procColorChanged(int color);
    void procFontSizeChanged(int index);
    void procFontNameChanged(int index);

private:
    void initUI();

    QString m_name;             // not used
    int m_unused[2];
    QComboBox *m_names;
    QComboBox *m_sizes;
    QLabel *m_nameLabel;
    QLabel *m_sizeLabel;
    QLabel *m_colorLabel;
    RTXColorLabel *m_color;
    RTXColorPanel *m_colors;
};

#endif
