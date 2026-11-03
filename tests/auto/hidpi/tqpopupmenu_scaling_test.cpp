/****************************************************************************
**
** HiDPI popup menu separator geometry and interaction
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqpopupmenu.h>
#include <tqevent.h>
#include <tqstyle.h>
#include <tqcommonstyle.h>
#include <tqpainter.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef TQT_HIDPI_BASELINE_ONLY
#include "../../../src/kernel/tquiscale_p.h"
#include "hidpi_private_runner_guard.h"
#else
namespace TQUiScale { static inline int scale(int value) { return value; } }
#endif

class PopupStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
};

class TestPopupMenu : public TQPopupMenu
{
public:
    using TQPopupMenu::itemHeight;
};

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }
    TQApplication app(argc, argv);
    PopupStyle style;
    TestPopupMenu menu;
    menu.setStyle(&style);
    menu.insertItem("Before");
    menu.insertSeparator();
    const int afterId = menu.insertItem("After");

    const int expected = TQUiScale::scale(2);
    if (menu.itemHeight(1) != expected) {
        fprintf(stderr, "separator height %d, expected %d\n", menu.itemHeight(1), expected);
        return 1;
    }

    menu.resize(menu.sizeHint());
    menu.show();
    app.processEvents();
    const TQRect before = menu.itemGeometry(0);
    const TQRect separator = menu.itemGeometry(1);
    const TQRect after = menu.itemGeometry(2);
    if (separator.height() != expected || before.bottom() >= separator.top() ||
        separator.bottom() >= after.top()) {
        fprintf(stderr, "bad item geometry: before=%d..%d separator=%d..%d after=%d..%d\n",
                before.top(), before.bottom(), separator.top(), separator.bottom(),
                after.top(), after.bottom());
        return 2;
    }
    const int hit = menu.idAt(after.center());
    if (hit != afterId) {
        fprintf(stderr, "hit test at the visible third row returned item %d, expected %d\n",
                hit, afterId);
        return 3;
    }

    const TQPoint clickPoint = after.center();
    TQMouseEvent pressEvent(TQEvent::MouseButtonPress, clickPoint,
                            TQt::LeftButton, TQt::LeftButton);
    TQApplication::sendEvent(&menu, &pressEvent);
    TQMouseEvent releaseEvent(TQEvent::MouseButtonRelease, clickPoint,
                              TQt::LeftButton, TQt::NoButton);
    TQApplication::sendEvent(&menu, &releaseEvent);
    app.processEvents();
    if (menu.isVisible()) {
        fprintf(stderr, "popup did not dismiss after clicking the measured item\n");
        menu.hide();
        return 4;
    }
    printf("separator=%d geometry=%d..%d hit=%d\n", menu.itemHeight(1),
           separator.top(), separator.bottom(), hit);
    return 0;
}
