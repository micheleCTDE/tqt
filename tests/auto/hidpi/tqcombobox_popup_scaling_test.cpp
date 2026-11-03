/****************************************************************************
**
** HiDPI geometry checks for custom TQComboBox popup rows
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqcombobox.h>
#include <tqlistbox.h>
#include <tqpopupmenu.h>
#include <tqobjectlist.h>
#include <tqcommonstyle.h>
#include <tqpainter.h>
#include <stdio.h>

#ifndef TQT_HIDPI_BASELINE_ONLY
#include "../../../src/kernel/tquiscale_p.h"
#else
namespace TQUiScale { static inline int scale(int value) { return value; } }
#endif

class PopupComboStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
    int styleHint(StyleHint hint, const TQStyleControlElementData &data,
                  ControlElementFlags flags, const TQStyleOption &option = TQStyleOption::Default,
                  TQStyleHintReturn *result = 0, const TQWidget *widget = 0) const
    {
        if (hint == SH_ComboBox_Popup)
            return 1;
        return TQCommonStyle::styleHint(hint, data, flags, option, result, widget);
    }
};

class CustomRow : public TQListBoxItem
{
    int rowHeight;
public:
    CustomRow(int height) : TQListBoxItem(), rowHeight(height) {}
    int height(const TQListBox *) const { return rowHeight; }
    int width(const TQListBox *) const { return 40; }
    int rtti() const { return 99; }
protected:
    void paint(TQPainter *p) { p->fillRect(0, 0, 40, rowHeight, TQt::red); }
};

int main(int argc, char **argv)
{
    TQApplication app(argc, argv);
    PopupComboStyle style;
    TQComboBox combo(false);
    combo.setStyle(&style);
    combo.listBox()->insertItem(new CustomRow(10));
    combo.listBox()->insertItem(new CustomRow(60));
    combo.show();
    combo.popup();
    app.processEvents();

    TQObjectList *popups = combo.queryList("TQPopupMenu", 0, false, false);
    TQPopupMenu *popup = popups && !popups->isEmpty()
        ? (TQPopupMenu *)popups->first() : 0;
    if (!popup) {
        fprintf(stderr, "combo popup was not created\n");
        delete popups;
        return 1;
    }
    const int expected = TQUiScale::scale(25);
    const TQRect row = popup->itemGeometry(0);
    const TQRect tallRow = popup->itemGeometry(1);
    if (row.height() != expected || tallRow.height() != 60) {
        fprintf(stderr, "custom row heights %d/%d, expected %d/60\n",
                row.height(), tallRow.height(), expected);
        delete popups;
        return 2;
    }
    popup->activateItemAt(1);
    app.processEvents();
    if (combo.currentItem() != 1) {
        fprintf(stderr, "activating the second popup row selected index %d, expected 1\n",
                combo.currentItem());
        delete popups;
        return 3;
    }
    printf("custom rows=%d/%d geometry=%d..%d,%d..%d\n", row.height(),
           tallRow.height(), row.top(), row.bottom(), tallRow.top(), tallRow.bottom());
    printf("selected=%d\n", combo.currentItem());
    popup->hide();
    combo.hide();
    delete popups;
    return 0;
}
