#ifndef VLPCANVASVIEW_H
#define VLPCANVASVIEW_H

/* VLPCanvasView: the 初中物理实验室 bench (vendor TU 0x55E830..0x56E8C0,
 * static initialiser 0x5608EC, moc code at 0x584570). A 320x214 QWidget
 * below the title bar: it holds the pieces of apparatus (g_utensilList),
 * creates them with the tool box's key, moves and edits them with the pen
 * and runs the simulation from a 200 ms timer.
 *
 * Verification: checked against the disassembly only. */

#include <qwidget.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qcolor.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include "vlpdefs.h"
#include "nk2pub.h"

class QTimer;
class QPopupMenu;
class QPaintEvent;
class QMouseEvent;
class VLPUtensil;

class VLPCanvasView : public QWidget
{
    Q_OBJECT
public:
    VLPCanvasView(QWidget* parent = 0, const char* name = 0, WFlags f = 0);
    ~VLPCanvasView();

    void openFromFile(const QString& file, const char* res);
    void saveToFile(const QString& file, const char* res);
    void play();
    void stop();
    void copy();
    void cut();
    void paste();
    void deleteObject(long ask);
    void lightAllBurner();
    void blackAllBurner();
    void setShowGrid(long b);
    void setBackgroundColor(const QColor& c);
    QColor backgroundColor() const;

    /* Inline getters (names ours). */
    long isPlaying() const { return m_bPlaying; }
    long isModified() const { return m_bModified; }
    long isGridShown() const { return m_bShowGrid; }

public slots:
    void newProject();
    void procLongPress();
    void procObjectAttribute();
    void procTiming();
    void setKey(UTENSIL_TYPE t);
    void expSetupChanged();
    void procExperimentSetup();
    void procBackgroundColor();

private slots:
    void toDeleteObject();

signals:
    void played();
    void stopped();
    void mousePressed();
    void copied();

protected:
    void paintEvent(QPaintEvent* e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent*);
#endif
    void mousePressEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);

private:
    void initVar();
    void initUI();
    void initPopupMenu();
    void drawGrid();
    void redraw();
    void drawMovingObject();
    long findObject(int x, int y);
    void toAdjustObject();
    void haveAdjustedObject();
    void toCreateObject();
    long createObject();
    VLPUtensil* createRuler();
    VLPUtensil* createBalance();
    VLPUtensil* createSpringBalance();
    VLPUtensil* createGraduatedFlask();
    VLPUtensil* createThermometer();
    VLPUtensil* createMercuryBaro();
    VLPUtensil* createLiquidPiez();
    VLPUtensil* createStopwatch();
    VLPUtensil* createLever();
    VLPUtensil* createPulleyGroup();
    VLPUtensil* createGrapnel();
    VLPUtensil* createBeaker();
    VLPUtensil* createOverflowCup();
    VLPUtensil* createAlcoholBurner();
    VLPUtensil* createHobDais();
    VLPUtensil* createWood();
    VLPUtensil* createStone();
    VLPUtensil* createMovingObject();
    VLPUtensil* createFireBallon();
    VLPUtensil* createPigboat();
    VLPUtensil* createTempCard();
    VLPUtensil* createNote();
    VLPUtensil* createPicture();
    VLPUtensil* createPoise();
    VLPUtensil* createPoiseBox();
    VLPUtensil* createFoam();
    VLPUtensil* createTable();
    VLPUtensil* createTinsel();

    QPixmap     m_buffer;           /* +156 what paintEvent shows (320x240) */
    QPixmap     m_backup;           /* +172 m_buffer without the drag feedback */
    QTimer*     m_longPressTimer;   /* +188 -> procLongPress() */
    QPopupMenu* m_popup;            /* +192 */
    QTimer*     m_timer;            /* +196 -> procTiming() */
    long        m_bLoading;         /* +200 pieces are being read back */
    QStringList m_clipList;         /* +204 the copied piece */
    QValueList<QImage> m_clipImages;    /* +208 */
    QColor      m_bgColor;          /* +212 */
    int         m_iLastTime;        /* +220 the last step, us (wraps) */
    int         m_iCurX;            /* +224 the pen now */
    int         m_iCurY;            /* +228 */
    int         m_iPressX;          /* +232 where the pen went down */
    int         m_iPressY;          /* +236 */
    long        m_bPressed;         /* +240 */
    long        m_bPlaying;         /* +244 */
    long        m_bModified;        /* +248 asks to save on new/open/close */
    long        m_bShowGrid;        /* +252 */
    long        m_bWasPlaying;      /* +256 play on when the pen goes up */
    QImage      m_gridImage;        /* +260 */
};

#endif /* VLPCANVASVIEW_H */
