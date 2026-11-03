/****************************************************************************
** HiDPI submenu placement and RTL geometry
**
** Copyright (C) 2026 Trinity Desktop Project
****************************************************************************/

#include <tqapplication.h>
#include <tqpopupmenu.h>
#include <tqcommonstyle.h>
#include <stdio.h>

#ifndef TQT_HIDPI_BASELINE_ONLY
#include "../../../src/kernel/tquiscale_p.h"
#include "hidpi_private_runner_guard.h"
#else
namespace TQUiScale { static inline int scale(int value) { return value; } }
#endif

class SubmenuStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
};

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    const bool rtl = argc > 1 && argv[1][0] == '1';
    TQApplication app(argc, argv);
    TQApplication::setReverseLayout(rtl);

    SubmenuStyle style;
    TQPopupMenu parent;
    TQPopupMenu child(&parent);
    parent.setStyle(&style);
    child.setStyle(&style);
    child.insertItem("Nested item");
    parent.insertItem("Submenu", &child);
    parent.popup(TQPoint(100, 100));
    app.processEvents();
    const TQRect item = parent.itemGeometry(0);
    const TQPoint itemGlobal = parent.mapToGlobal(item.topLeft());
    const TQSize childSize = child.sizeHint();

    parent.activateItemAt(0);
    app.processEvents();
    if (!child.isVisible()) {
        fprintf(stderr, "submenu did not open\n");
        return 1;
    }

    const int hMargin = TQUiScale::scale(6);
    const int vMargin = TQUiScale::scale(2);
    const int expectedX = rtl ? itemGlobal.x() + hMargin - childSize.width()
                              : itemGlobal.x() + item.width() - 1 - hMargin;
    const int expectedY = itemGlobal.y() + vMargin;
    const TQRect actual = child.geometry();
    if (actual.x() != expectedX || actual.y() != expectedY) {
        fprintf(stderr, "rtl=%d item=%d,%d %dx%d submenu=%d,%d expected=%d,%d\n",
                rtl, itemGlobal.x(), itemGlobal.y(), item.width(), item.height(),
                actual.x(), actual.y(), expectedX, expectedY);
        return 2;
    }

    printf("rtl=%d margin=%d,%d submenu=%d,%d %dx%d\n", rtl,
           hMargin, vMargin, actual.x(), actual.y(), actual.width(), actual.height());
    parent.hide();
    return 0;
}
