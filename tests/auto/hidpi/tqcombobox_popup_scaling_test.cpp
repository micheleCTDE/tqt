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
#include <tqevent.h>
#include <tqimage.h>
#include <tqpixmap.h>
#include <stdio.h>

#ifndef TQT_HIDPI_BASELINE_ONLY
#include "../../../src/kernel/tquiscale_p.h"
#include "hidpi_private_runner_guard.h"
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
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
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
    if (row.bottom() + 1 != tallRow.top()) {
        fprintf(stderr, "custom popup rows overlap or leave a gap: %d..%d then %d..%d\n",
                row.top(), row.bottom(), tallRow.top(), tallRow.bottom());
        delete popups;
        return 4;
    }

    const TQImage popupImage = TQPixmap::grabWidget(popup).convertToImage();
    int firstRowPixels = 0;
    int tallRowPixels = 0;
    for (int y = 0; y < popupImage.height(); ++y) {
        for (int x = 0; x < popupImage.width(); ++x) {
            if ((popupImage.pixel(x, y) & 0x00ffffff) != 0x00ff0000)
                continue;
            if (row.contains(TQPoint(x, y)))
                ++firstRowPixels;
            else if (tallRow.contains(TQPoint(x, y)))
                ++tallRowPixels;
            else {
                fprintf(stderr, "custom row paint escaped its item geometry at %d,%d\n", x, y);
                delete popups;
                return 5;
            }
        }
    }
    if (firstRowPixels == 0 || tallRowPixels == 0) {
        fprintf(stderr, "custom row paint missing: red pixels %d/%d\n",
                firstRowPixels, tallRowPixels);
        delete popups;
        return 6;
    }
    const TQPoint clickPoint = tallRow.center();
    TQMouseEvent pressEvent(TQEvent::MouseButtonPress, clickPoint,
                            TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(popup, &pressEvent);
    TQMouseEvent releaseEvent(TQEvent::MouseButtonRelease, clickPoint,
                              TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(popup, &releaseEvent);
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
