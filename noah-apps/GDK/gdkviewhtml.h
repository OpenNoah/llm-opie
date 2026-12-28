// GDKViewHtml: a theme: question, picture, and the solution step by step. With a drawing (*.dms, libdms) for the theme,
// the lines, circles and areas a step speaks of are painted in it.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKVIEWHTML_H
#define GDKVIEWHTML_H

#include <qcanvas.h>
#include "nk2window.h"
#include "nk2noh.h"
#include "gdkpublic.h"
#include "gdkcodes.h"
#include "gdkparse.h"

class QTextBrowser;
class NK2SkinButton;
class DMS;
class DMathView;
class DMSPoint;
class DMSLine;
class DMSThreeCircle;
class DMSRegion;

#define GDK_MAX_STEPS 2000
#define GDK_MAX_PICS 1000
#define GDK_DRAWINGS 10
#define GDK_LINES 60
#define GDK_CIRCLES 6
#define GDK_REGIONS 10

class GDKViewHtml : public NK2Window
{
    Q_OBJECT
public:
    // path: the theme's path in the pack ("folder\\..\\number"); content: its text.
    GDKViewHtml(tagFileItemStruct item, const QString &path, const QString &content, QWidget *parent = 0,
                const char *name = 0);
    ~GDKViewHtml();

    static void showWindow(tagFileItemStruct item, const QString &path, const QString &content,
                           QWidget *parent = 0, const char *name = 0);

private slots:
    void procGoto();
    void showSameHtml();
    void showAttribute();
    void showFavorites();
    void refreshPackages();
    void procTitleButtonClicked();

protected:
    virtual void closeEvent(QCloseEvent *e);
    virtual void showEvent(QShowEvent *e);
    virtual void keyReleaseEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *e);
#endif

private:
    void initUI();
    void initTitleWidgets();
    void changeTextViewFont();
    void ReadHtml(QString content);
    // Shows the drawing file, or no drawing.
    void showImage(bool show, QString file);
    void ImgDemo(tagGdkParse parse);
    // The kind of a drawing's item (0: none of interest), and its name.
    int GetAttrValue(QValueListIterator<QCanvasItem *> it);
    QString GetAttrName(QValueListIterator<QCanvasItem *> it, int kind);
    // The theme's number: the last part of its path.
    QString decomposePath(QString path);
    QString getImageLoad(QString name);
    void RemoveFile(QString file);
    static void freeWindow();

    NK2SkinButton *m_btnGoto;
    NK2SkinButton *m_btnSame;
    NK2SkinButton *m_btnAttribute;
    NK2SkinButton *m_btnFavorites;
    NK2SkinButton *m_btnRefresh;
    NK2SkinButton *m_btnZoom;
    QTextBrowser *m_question;
    QTextBrowser *m_solution;
    QCanvasItemList m_items;            // the drawing's
    DMS *m_dms;
    DMathView *m_view;
    DMSLine *m_lines[GDK_LINES];
    DMSPoint *m_points[6];              // the corners the text names: ABC and, for a second triangle, DEF
    DMSThreeCircle *m_circles[GDK_CIRCLES];
    DMSRegion *m_regions[GDK_REGIONS];
    int m_lineKind;                     // GetAttrValue()'s details: 0 line, 1 ray, 2 segment
    bool m_textKind;
    bool m_pointKind;
    int m_circleKind;
    int m_angleKind;
    tagFileItemStruct m_item;
    QString m_file;                     // the drawing shown
    QString m_path;
    QString m_no;                       // the theme's number
    QString m_content;
    bool m_unused2;
    bool m_hasImage;                    // the drawing is loaded
    bool m_drawingFound[GDK_DRAWINGS];
    bool m_show;                        // there is a drawing for the current step
    QString m_drawings[GDK_DRAWINGS];   // the names of the drawings in the solution
    QString m_problem;
    QString m_title;
    QString m_solve;
    QString m_steps[GDK_MAX_STEPS];
    QString m_shown;                    // the steps before the current one
    QString m_step;                     // the current step
    QString m_unused3;
    int m_curDrawing;
    int m_drawingCount;
    int m_drawingStep;                  // the step the current drawing belongs to
    int m_stepCount;
    int m_titlePos;
    int m_solvePos;
    int m_problemPos;
    int m_curStep;
    int m_width;                        // of the drawing
    int m_height;
    QString m_pics[GDK_MAX_PICS];       // the pictures copied to /tmp
    QString m_packFile;                 // the drawing in the pack
    QString m_tmpFile;                  // its copy
    int m_picCount;
#ifdef NOAH_HOST_RESIZE
    void place(bool drawing);           // the drawing and the two texts, in the vendor's proportions
    tagGdkParse *m_demo;                // what is painted in the drawing
#endif

    static GDKViewHtml *s_pWindow;
    static ulong s_dwCurFontSize;
};

#endif
