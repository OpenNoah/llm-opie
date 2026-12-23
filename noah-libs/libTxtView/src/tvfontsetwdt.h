#ifndef TVFONTSETWDT_H
#define TVFONTSETWDT_H

// TVFontSetWdt: the options tab: font size (Little 12, Middle 16, Large 24 pixels),
// font colour (TVPalette) and background picture (TVOptionPreview, which shows the
// result). The options live in the [Font] group of /Settings/txtview/option.conf
// (FontSize, FontColor, Background).

#include <nmqwidget.h>

class QHButtonGroup;
class TVPalette;
class TVOptionPreview;

class TVFontSetWdt : public NMQWidget
{
    Q_OBJECT
public:
    TVFontSetWdt(QWidget *parent = 0, const char *name = 0);
    ~TVFontSetWdt();

    void loadConfig();

public slots:
    void saveConfig();

private slots:
    void procFontSizeClicked(int id);

signals:
    void signal_fontsizeChanged(int size);

protected:
    void initUI();
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *e);
#endif
    virtual void paintEvent(QPaintEvent *e);

private:
    QHButtonGroup   *m_sizeGroup;
    TVPalette       *m_palette;
    TVOptionPreview *m_preview;
    int              m_reserved[3];     // never used (the vendor allocates 0xe0 bytes)
};

#endif
