#ifndef TVOPTIONPREVIEW_H
#define TVOPTIONPREVIEW_H

// TVOptionPreview: "Text Preview" in the chosen font size and colour on the chosen
// background picture (bg_00 .. bg_10), with arrow buttons to step through the pictures.

#include <qwidget.h>

class TVFrameLabel;
class TVSkinButton;

class TVOptionPreview : public QWidget
{
    Q_OBJECT
    friend class TVFontSetWdt;      // saveConfig reads the three values
public:
    TVOptionPreview(QWidget *parent = 0, const char *name = 0, WFlags f = 0);

public slots:
    void setBackgroundPicture(int n);
    void setFontSize(int size);
    void setFontColor(long color);

private slots:
    void procLeftBtnClicked();
    void procRightBtnClicked();

protected:
    void initUI();

private:
    TVFrameLabel *m_label;
    TVSkinButton *m_left;
    TVSkinButton *m_right;
    long          m_fontColor;      // 0xRRGGBB
    int           m_fontSize;       // pixels
    int           m_background;     // picture number, 0..10
};

#endif
