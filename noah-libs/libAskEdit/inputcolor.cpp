// The colours of the formula editor, taken from a widget made for that alone (libAskEdit.so).
#include "inputcolor.h"

#include <qwidget.h>

QWidget gc_colorWidget;

QColor InputColor_background(gc_colorWidget.colorGroup().background());
QColor InputColor_caretLight(Qt::red);
QColor InputColor_caretDark(Qt::gray);
QColor InputColor_selectionLight(gc_colorWidget.colorGroup().background());
QColor InputColor_selectionDark(Qt::blue);
QColor InputColor_standard(gc_colorWidget.colorGroup().foreground());
QColor InputColor_boxLight(gc_colorWidget.colorGroup().foreground());
QColor InputColor_boxDark(Qt::gray);
QColor InputColor_viewerBackground(Qt::gray);
