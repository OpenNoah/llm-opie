// Ties the formula, its caret and the window together (libAskEdit.so).
#ifndef INPUTHANDLE_H
#define INPUTHANDLE_H

#include <qstring.h>

class BBox;
class Caret;
class EditPane;
class MathMLImageCreator;

class InputHandle
{
public:
    InputHandle();
    ~InputHandle();

    void setFocus();
    Caret *getCaret();
    void setCaret(Caret *caret);
    EditPane *getEditPane();
    void setEditPane(EditPane *pane);
    BBox *getCurrentBox();
    void setRoot(BBox *root);
    BBox *getRoot();
    MathMLImageCreator *getMathmlImageCreator();
    void setMathmlImageCreator(MathMLImageCreator *creator);
    int getScale();
    void setScale(int scale);
    QString getFontFace();
    void setFontFace(const QString &face);
    void setCurrentBox(BBox *box);
    void ensureCaretVisible();
    void setEditPaneSize(long width, long height);
    void repaint();
    QString getMathML();
    void allotMathML_to_child(QString s);
    void createFormMathML(const QString &s);

private:
    BBox *currentBox;           // 0
    BBox *root;                 // 4
    EditPane *editPane;         // 8
    Caret *caret;               // 12
    MathMLImageCreator *mathmlImageCreator;     // 16
    int scale;                  // 20
    QString fontFace;           // 24
};

#endif
