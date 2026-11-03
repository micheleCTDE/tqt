/****************************************************************************
**
** TQCommonStyle checkbox scale integration test
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqcheckbox.h>
#include <tqcommonstyle.h>
#include <tqimage.h>
#include <tqpainter.h>
#include <tqpixmap.h>
#include <tqpopupmenu.h>
#include <tqpushbutton.h>
#include <tqradiobutton.h>
#include <tqslider.h>
#include <tqtoolbutton.h>
#include <tqevent.h>
#include <tqtimer.h>
#include <tqwindowsstyle.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hidpi_private_runner_guard.h"

class TestCheckBox : public TQCheckBox
{
public:
    TestCheckBox() : TQCheckBox((TQWidget *)0) {}
    bool accepts(const TQPoint &point) const { return hitButton(point); }
    void paintButton(TQPainter *painter) { drawButton(painter); }
};

class TestRadioButton : public TQRadioButton
{
public:
    TestRadioButton() : TQRadioButton((TQWidget *)0) {}
    bool accepts(const TQPoint &point) const { return hitButton(point); }
    void paintButton(TQPainter *painter) { drawButton(painter); }
};

class TestPushButton : public TQPushButton
{
public:
    TestPushButton() : TQPushButton((TQWidget *)0) {}
    bool accepts(const TQPoint &point) const { return hitButton(point); }
    void paintButton(TQPainter *painter) { drawButton(painter); }
};

class TestToolButton : public TQToolButton
{
public:
    TestToolButton() : TQToolButton((TQWidget *)0) {}
    void paintButton(TQPainter *painter) { drawButton(painter); }
    void pressAt(const TQPoint &point)
    {
        TQMouseEvent event(TQEvent::MouseButtonPress, point,
                           TQt::LeftButton, TQt::LeftButton);
        mousePressEvent(&event);
    }
};

class PopupShowProbe : public TQObject
{
public:
    PopupShowProbe() : shown(false) {}
    bool eventFilter(TQObject *, TQEvent *event)
    {
        if (event->type() == TQEvent::Show)
            shown = true;
        return false;
    }
    bool shown;
};

class TestCommonStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
};

static int expectedScaled(int value, double factor)
{
    const double scaled = value * factor;
    return scaled < 0.0 ? (int)(scaled - 0.5) : (int)(scaled + 0.5);
}

int main(int argc, char **argv)
{
    if (!tdeHidpiPrivateRunnerIsActive()) {
        fprintf(stderr, "fixture must be launched by run-private-desktop\n");
        return 86;
    }

    TQApplication app(argc, argv);
    TestCommonStyle commonStyle;
    TQStyle &style = commonStyle;
    TestCheckBox checkBox;
    checkBox.setStyle(&commonStyle);

    const char *scaleValue = getenv("TQT_UI_SCALE");
    double factor = 1.0;
    if (scaleValue && strcmp(scaleValue, "1.25") == 0) factor = 1.25;
    else if (scaleValue && strcmp(scaleValue, "1.5") == 0) factor = 1.5;
    else if (scaleValue && strcmp(scaleValue, "1.75") == 0) factor = 1.75;
    else if (scaleValue && strcmp(scaleValue, "2.0") == 0) factor = 2.0;
    const char *disabled = getenv("TQT_UI_SCALE_DISABLE");
    if (disabled && disabled[0] && strcmp(disabled, "0") != 0)
        factor = 1.0;

    const int expectedWidth = expectedScaled(13, factor);
    const int expectedHeight = expectedScaled(13, factor);
    const int expectedPadding = expectedScaled(4, factor);
    const int expectedRecommendedHeight = expectedHeight > expectedPadding ? expectedHeight : expectedPadding;
    if (style.pixelMetric(TQStyle::PM_IndicatorWidth, &checkBox) != expectedWidth ||
        style.pixelMetric(TQStyle::PM_IndicatorHeight, &checkBox) != expectedHeight) {
        fprintf(stderr, "indicator metrics do not match scale %.2f\n", factor);
        return 1;
    }

    // Slider layout dimensions are intrinsic TQt geometry, while the style
    // retains control of its own cross-axis thickness metric.
    TQSlider horizontalSlider(TQSlider::Horizontal, (TQWidget *)0);
    TQSlider verticalSlider(TQSlider::Vertical, (TQWidget *)0);
    horizontalSlider.setStyle(&commonStyle);
    verticalSlider.setStyle(&commonStyle);
    horizontalSlider.setTickmarks(TQSlider::Both);
    verticalSlider.setTickmarks(TQSlider::Both);
    const int expectedSliderLength = expectedScaled(84, factor);
    const int sliderThickness = style.pixelMetric(TQStyle::PM_SliderThickness, &horizontalSlider);
    const int expectedTickSpace = expectedScaled(5, factor);
    const TQSize expectedHorizontalSlider(expectedSliderLength,
        sliderThickness + 2 * expectedTickSpace);
    const TQSize expectedVerticalSlider(expectedHorizontalSlider.height(),
                                        expectedHorizontalSlider.width());
    if (horizontalSlider.sizeHint() != expectedHorizontalSlider ||
        verticalSlider.sizeHint() != expectedVerticalSlider) {
        fprintf(stderr, "slider layout size does not scale intrinsic length/tick spacing: H=%dx%d V=%dx%d expected H=%dx%d V=%dx%d\n",
                horizontalSlider.sizeHint().width(), horizontalSlider.sizeHint().height(),
                verticalSlider.sizeHint().width(), verticalSlider.sizeHint().height(),
                expectedHorizontalSlider.width(), expectedHorizontalSlider.height(),
                expectedVerticalSlider.width(), expectedVerticalSlider.height());
        return 1;
    }

    const TQSize recommended = checkBox.sizeHint();
    if (recommended.width() != expectedWidth || recommended.height() != expectedRecommendedHeight) {
        fprintf(stderr, "checkbox recommended size is %dx%d, expected %dx%d\n",
                recommended.width(), recommended.height(), expectedWidth,
                expectedRecommendedHeight);
        return 1;
    }
    checkBox.resize(recommended);

    const TQRect indicator = style.subRect(TQStyle::SR_CheckBoxIndicator, &checkBox);
    const TQRect focus = style.subRect(TQStyle::SR_CheckBoxFocusRect, &checkBox);
    if (indicator.size() != TQSize(expectedWidth, expectedHeight) ||
        !focus.contains(indicator.center())) {
        fprintf(stderr, "indicator geometry and interactive area disagree\n");
        return 1;
    }
    if (!checkBox.accepts(indicator.center()) ||
        checkBox.accepts(TQPoint(indicator.right() + 1, indicator.center().y()))) {
        fprintf(stderr, "checkbox hit area does not match the indicator geometry\n");
        return 1;
    }

    TestCheckBox labeledCheckBox;
    labeledCheckBox.setText("Scale");
    labeledCheckBox.setStyle(&commonStyle);
    TQPainter measurePainter(&labeledCheckBox);
    const TQSize labelSize = style.itemRect(&measurePainter, TQRect(0, 0, 1, 1),
                                            TQStyle::ShowPrefix, false, 0,
                                            labeledCheckBox.text()).size();
    measurePainter.end();
    const TQSize labeledRecommended = labeledCheckBox.sizeHint();
    const int expectedLabeledWidth = labelSize.width() + expectedWidth - 1 + expectedScaled(10, factor);
    const int labelPadding = expectedScaled(4, factor);
    const int expectedLabeledHeight = labelSize.height() + labelPadding > expectedHeight
        ? labelSize.height() + labelPadding : expectedHeight;
    if (labeledRecommended.width() != expectedLabeledWidth ||
        labeledRecommended.height() != expectedLabeledHeight) {
        fprintf(stderr, "labeled checkbox sizeHint did not scale its fixed spacing\n");
        return 1;
    }
    labeledCheckBox.resize(labeledRecommended);
    const TQRect labeledIndicator = style.subRect(TQStyle::SR_CheckBoxIndicator, &labeledCheckBox);
    const TQRect labelContents = style.subRect(TQStyle::SR_CheckBoxContents, &labeledCheckBox);
    if (labelContents.left() != labeledIndicator.right() + expectedScaled(6, factor) ||
        !labeledCheckBox.accepts(labelContents.center())) {
        fprintf(stderr, "checkbox label/interaction mismatch: indicator right=%d, contents left=%d, expected=%d, hit=%d\n",
                labeledIndicator.right(), labelContents.left(),
                labeledIndicator.right() + expectedScaled(6, factor),
                labeledCheckBox.accepts(labelContents.center()));
        return 1;
    }

    TQPixmap rendered(recommended);
    const TQColor background = checkBox.colorGroup().background();
    rendered.fill(background);
    TQPainter painter(&rendered);
    checkBox.paintButton(&painter);
    painter.end();
    const TQImage image = rendered.convertToImage();

    bool inkInsideIndicator = false;
    for (int y = 0; y < rendered.height(); ++y) {
        for (int x = 0; x < rendered.width(); ++x) {
            if (image.pixel(x, y) == background.rgb())
                continue;
            if (!indicator.contains(x, y)) {
                fprintf(stderr, "checkbox drawing escaped its indicator geometry\n");
                return 1;
            }
            inkInsideIndicator = true;
        }
    }
    if (!inkInsideIndicator) {
        fprintf(stderr, "checkbox indicator was not drawn\n");
        return 1;
    }

    TestRadioButton radioButton;
    radioButton.setStyle(&commonStyle);
    const int expectedRadioWidth = expectedScaled(12, factor);
    const int expectedRadioHeight = expectedScaled(12, factor);
    if (style.pixelMetric(TQStyle::PM_ExclusiveIndicatorWidth, &radioButton) != expectedRadioWidth ||
        style.pixelMetric(TQStyle::PM_ExclusiveIndicatorHeight, &radioButton) != expectedRadioHeight) {
        fprintf(stderr, "radio indicator metrics do not match scale %.2f\n", factor);
        return 1;
    }
    const TQSize radioRecommended = radioButton.sizeHint();
    if (radioRecommended != TQSize(expectedRadioWidth, expectedRadioHeight)) {
        fprintf(stderr, "unlabeled radio sizeHint is %dx%d, expected %dx%d\n",
                radioRecommended.width(), radioRecommended.height(),
                expectedRadioWidth, expectedRadioHeight);
        return 1;
    }
    radioButton.resize(radioRecommended);
    const TQRect radioIndicator = style.subRect(TQStyle::SR_RadioButtonIndicator, &radioButton);
    const TQRect radioFocus = style.subRect(TQStyle::SR_RadioButtonFocusRect, &radioButton);
    if (radioIndicator.size() != TQSize(expectedRadioWidth, expectedRadioHeight) ||
        !radioFocus.contains(radioIndicator.center()) ||
        !radioButton.accepts(radioIndicator.center())) {
        fprintf(stderr, "radio indicator geometry and hit area disagree\n");
        return 1;
    }

    TestRadioButton labeledRadio;
    labeledRadio.setText("Scale");
    labeledRadio.setStyle(&commonStyle);
    TQPainter radioMeasurePainter(&labeledRadio);
    const TQSize radioLabelSize = style.itemRect(&radioMeasurePainter, TQRect(0, 0, 1, 1),
                                                TQStyle::ShowPrefix, false, 0,
                                                labeledRadio.text()).size();
    radioMeasurePainter.end();
    const TQSize labeledRadioRecommended = labeledRadio.sizeHint();
    const int expectedRadioLabelWidth = radioLabelSize.width() + expectedRadioWidth - 1 + expectedScaled(10, factor);
    const int expectedRadioLabelHeight = radioLabelSize.height() + expectedScaled(4, factor) > expectedRadioHeight
        ? radioLabelSize.height() + expectedScaled(4, factor) : expectedRadioHeight;
    if (labeledRadioRecommended.width() != expectedRadioLabelWidth ||
        labeledRadioRecommended.height() != expectedRadioLabelHeight) {
        fprintf(stderr, "labeled radio sizeHint does not match scaled fixed spacing\n");
        return 1;
    }
    labeledRadio.resize(labeledRadioRecommended);
    const TQRect labeledRadioIndicator = style.subRect(TQStyle::SR_RadioButtonIndicator, &labeledRadio);
    const TQRect radioContents = style.subRect(TQStyle::SR_RadioButtonContents, &labeledRadio);
    const TQRect labeledRadioFocus = style.subRect(TQStyle::SR_RadioButtonFocusRect, &labeledRadio);
    if (radioContents.left() != labeledRadioIndicator.right() + expectedScaled(6, factor) ||
        abs(labeledRadioIndicator.center().y() - radioContents.center().y()) > 1 ||
        !labeledRadioFocus.contains(radioContents.center()) ||
        !labeledRadio.accepts(radioContents.center())) {
        fprintf(stderr, "radio text spacing, focus geometry, and hit area disagree: contents=%d,%d %dx%d indicator=%d,%d %dx%d focus=%d,%d %dx%d hit=%d\n",
                radioContents.x(), radioContents.y(), radioContents.width(), radioContents.height(),
                labeledRadioIndicator.x(), labeledRadioIndicator.y(), labeledRadioIndicator.width(), labeledRadioIndicator.height(),
                labeledRadioFocus.x(), labeledRadioFocus.y(), labeledRadioFocus.width(), labeledRadioFocus.height(),
                labeledRadio.accepts(radioContents.center()));
        return 1;
    }

    TQPixmap radioRendered(radioRecommended);
    radioRendered.fill(background);
    radioButton.setChecked(true);
    TQPainter radioPainter(&radioRendered);
    radioButton.paintButton(&radioPainter);
    radioPainter.end();
    const TQImage radioImage = radioRendered.convertToImage();
    bool radioInkInsideIndicator = false;
    for (int y = 0; y < radioRendered.height(); ++y) {
        for (int x = 0; x < radioRendered.width(); ++x) {
            if (radioImage.pixel(x, y) == background.rgb())
                continue;
            if (!radioIndicator.contains(x, y)) {
                fprintf(stderr, "radio drawing escaped its indicator geometry\n");
                return 1;
            }
            radioInkInsideIndicator = true;
        }
    }
    if (!radioInkInsideIndicator) {
        fprintf(stderr, "radio indicator was not drawn\n");
        return 1;
    }

    TestPushButton pushButton;
    pushButton.setText("Scale");
    pushButton.setStyle(&commonStyle);
    const TQSize pushLabelSize = pushButton.fontMetrics().size(TQStyle::ShowPrefix,
                                                              pushButton.text());
    const int expectedPushFrame = 2;
    const int expectedPushMargin = expectedScaled(6, factor);
    const TQSize expectedPushSize(pushLabelSize.width() + expectedPushMargin + 2 * expectedPushFrame,
                                  pushLabelSize.height() + expectedPushMargin + 2 * expectedPushFrame);
    const TQSize pushRecommended = pushButton.sizeHint();
    if (pushRecommended != expectedPushSize) {
        fprintf(stderr, "push button sizeHint is %dx%d, expected %dx%d\n",
                pushRecommended.width(), pushRecommended.height(),
                expectedPushSize.width(), expectedPushSize.height());
        return 1;
    }
    pushButton.resize(pushRecommended);
    const TQRect pushContents = style.subRect(TQStyle::SR_PushButtonContents, &pushButton);
    if (pushContents.left() != expectedPushFrame || pushContents.top() != expectedPushFrame ||
        !pushButton.accepts(TQPoint(0, 0)) ||
        !pushButton.accepts(TQPoint(pushRecommended.width() - 1, pushRecommended.height() - 1)) ||
        pushButton.accepts(TQPoint(pushRecommended.width(), pushRecommended.height()))) {
        fprintf(stderr, "push button content geometry or hit area is inconsistent\n");
        return 1;
    }

    TQPixmap pushRendered(pushRecommended);
    pushRendered.fill(background);
    TQPainter pushPainter(&pushRendered);
    pushButton.paintButton(&pushPainter);
    pushPainter.end();
    const TQImage pushImage = pushRendered.convertToImage();
    const int expectedPushBorder = expectedScaled(1, factor);
    const TQColorGroup pushColors = pushButton.colorGroup();
    if (pushImage.pixel(5, 0) != pushColors.light().rgb() ||
        pushImage.pixel(5, expectedPushBorder - 1) != pushColors.light().rgb() ||
        (expectedPushBorder == 1 && pushImage.pixel(5, 1) != pushColors.button().rgb())) {
        fprintf(stderr, "push button border drawing does not match scaled fixed line width %d\n",
                expectedPushBorder);
        return 1;
    }
    bool pushInkInside = false;
    for (int y = 0; y < pushRendered.height(); ++y) {
        for (int x = 0; x < pushRendered.width(); ++x) {
            if (pushImage.pixel(x, y) != background.rgb()) {
                pushInkInside = true;
                break;
            }
        }
        if (pushInkInside)
            break;
    }
    if (!pushInkInside) {
        fprintf(stderr, "push button produced no visible drawing\n");
        return 1;
    }

    TestToolButton toolButton;
    toolButton.setStyle(&commonStyle);
    toolButton.setText("Tools");
    toolButton.setAutoRaise(false);
    const TQSize toolContents(32, 24);
    const TQSize toolRecommended = style.sizeFromContents(TQStyle::CT_ToolButton,
                                                          &toolButton, toolContents);
    const TQSize expectedToolRecommended(toolContents.width() + expectedScaled(6, factor),
                                         toolContents.height() + expectedScaled(5, factor));
    if (toolRecommended != expectedToolRecommended) {
        fprintf(stderr, "tool button contents size is %dx%d, expected %dx%d\n",
                toolRecommended.width(), toolRecommended.height(),
                expectedToolRecommended.width(), expectedToolRecommended.height());
        return 1;
    }

    TQPopupMenu toolPopup;
    PopupShowProbe popupProbe;
    toolPopup.installEventFilter(&popupProbe);
    toolButton.setPopup(&toolPopup);
    toolButton.setPopupDelay(0);
    toolButton.resize(64, 32);
    const TQRect toolMain = style.querySubControlMetrics(TQStyle::CC_ToolButton,
                                                         &toolButton, TQStyle::SC_ToolButton);
    const TQRect toolMenu = style.querySubControlMetrics(TQStyle::CC_ToolButton,
                                                         &toolButton, TQStyle::SC_ToolButtonMenu);
    const int expectedMenuWidth = style.pixelMetric(TQStyle::PM_MenuButtonIndicator,
                                                     &toolButton);
    if (!toolMain.isValid() || !toolMenu.isValid() || toolMenu.width() != expectedMenuWidth ||
        toolMain.left() != 0 || toolMenu.right() != toolButton.width() - 1 ||
        toolMain.right() + 1 != toolMenu.left() ||
        !toolMenu.contains(TQPoint(toolMenu.center()))) {
        fprintf(stderr, "tool button main/menu geometry is inconsistent at %.0f%%\n", factor * 100.0);
        return 1;
    }

    // TQToolButton::mousePressEvent uses the style's menu subcontrol rectangle
    // to decide which region opens its popup. Exercise that same live path.
    TQTimer::singleShot(100, &toolPopup, TQ_SLOT(hide()));
    toolButton.pressAt(toolMenu.center());
    if (!popupProbe.shown) {
        fprintf(stderr, "tool button popup subcontrol did not activate\n");
        return 1;
    }

    TQPixmap toolRendered(toolButton.size());
    toolRendered.fill(background);
    TQPainter toolPainter(&toolRendered);
    toolButton.paintButton(&toolPainter);
    toolPainter.end();
    const TQImage toolImage = toolRendered.convertToImage();
    const int expectedToolBorder = expectedScaled(1, factor);
    const int expectedFocusInset = expectedScaled(3, factor);
    const TQColorGroup toolColors = toolButton.colorGroup();
    if (toolImage.pixel(0, toolButton.height() / 2) != toolColors.light().rgb() ||
        (expectedToolBorder > 1 &&
         toolImage.pixel(expectedToolBorder - 1, toolButton.height() / 2) != toolColors.light().rgb()) ||
        toolImage.pixel(expectedToolBorder, toolButton.height() / 2) != toolColors.button().rgb()) {
        fprintf(stderr, "tool button bevel pixels do not match scaled width %d\n", expectedToolBorder);
        return 1;
    }
    // Supply the focus control flag directly to the style dispatch so this
    // geometry can be tested without depending on a window manager to assign
    // X focus. The widget identity and dimensions remain those of a real button.
    TQStyleControlElementData focusedToolData;
    focusedToolData.widgetObjectTypes.append("TQToolButton");
    focusedToolData.rect = TQRect(0, 0, toolButton.width(), toolButton.height());
    TQPixmap focusedToolRendered(toolButton.size());
    focusedToolRendered.fill(background);
    TQPainter focusedToolPainter(&focusedToolRendered);
    style.drawComplexControl(TQStyle::CC_ToolButton, &focusedToolPainter,
                             focusedToolData, TQStyle::CEF_HasFocus,
                             focusedToolData.rect, toolColors,
                             TQStyle::Style_Enabled | TQStyle::Style_Raised,
                             TQStyle::SC_ToolButton, TQStyle::SC_None,
                             TQStyleOption::Default, &toolButton);
    focusedToolPainter.end();
    const TQImage focusedToolImage = focusedToolRendered.convertToImage();
    if (focusedToolImage.pixel(expectedFocusInset, expectedFocusInset) != toolColors.foreground().rgb()) {
        fprintf(stderr, "tool button focus frame does not use scaled inset %d\n", expectedFocusInset);
        return 1;
    }
    bool toolInkInside = false;
    for (int y = 0; y < toolRendered.height(); ++y) {
        for (int x = 0; x < toolRendered.width(); ++x) {
            if (toolImage.pixel(x, y) != background.rgb()) {
                toolInkInside = true;
                break;
            }
        }
        if (toolInkInside)
            break;
    }
    if (!toolInkInside) {
        fprintf(stderr, "tool button produced no visible drawing\n");
        return 1;
    }
    unsigned long toolImageHash = 1469598103934665603UL;
    for (int y = 0; y < toolImage.height(); ++y) {
        for (int x = 0; x < toolImage.width(); ++x) {
            toolImageHash ^= toolImage.pixel(x, y);
            toolImageHash *= 1099511628211UL;
        }
    }

    TQWindowsStyle windowsStyle;
    TQStyle &windowsTqtStyle = windowsStyle;
    TestToolButton windowsToolButton;
    windowsToolButton.setStyle(&windowsStyle);
    windowsToolButton.setText("Tools");
    windowsToolButton.setAutoRaise(false);
    const TQSize windowsToolRecommended = windowsTqtStyle.sizeFromContents(
        TQStyle::CT_ToolButton, &windowsToolButton, toolContents);
    if (windowsToolRecommended != expectedToolRecommended) {
        fprintf(stderr, "Windows tool button size does not match the common geometry\n");
        return 1;
    }
    TQPopupMenu windowsToolPopup;
    PopupShowProbe windowsPopupProbe;
    windowsToolPopup.installEventFilter(&windowsPopupProbe);
    windowsToolButton.setPopup(&windowsToolPopup);
    windowsToolButton.setPopupDelay(0);
    windowsToolButton.resize(64, 32);
    const TQRect windowsToolMain = windowsTqtStyle.querySubControlMetrics(
        TQStyle::CC_ToolButton, &windowsToolButton, TQStyle::SC_ToolButton);
    const TQRect windowsToolMenu = windowsTqtStyle.querySubControlMetrics(
        TQStyle::CC_ToolButton, &windowsToolButton, TQStyle::SC_ToolButtonMenu);
    if (!windowsToolMain.isValid() || !windowsToolMenu.isValid() ||
        windowsToolMain.right() + 1 != windowsToolMenu.left() ||
        windowsToolMenu.right() != windowsToolButton.width() - 1) {
        fprintf(stderr, "Windows tool button popup geometry is inconsistent\n");
        return 1;
    }
    TQTimer::singleShot(100, &windowsToolPopup, TQ_SLOT(hide()));
    windowsToolButton.pressAt(windowsToolMenu.center());
    if (!windowsPopupProbe.shown) {
        fprintf(stderr, "Windows tool button popup area did not activate\n");
        return 1;
    }
    TQPixmap windowsToolRendered(windowsToolButton.size());
    windowsToolRendered.fill(background);
    TQPainter windowsToolPainter(&windowsToolRendered);
    windowsToolButton.paintButton(&windowsToolPainter);
    windowsToolPainter.end();
    const TQImage windowsToolImage = windowsToolRendered.convertToImage();
    const int expectedWindowsToolBorder = expectedScaled(2, factor);
    const TQColorGroup windowsToolColors = windowsToolButton.colorGroup();
    const int windowsToolSampleX = 20;
    if (windowsToolImage.pixel(windowsToolSampleX, windowsToolButton.height() - 1) !=
            windowsToolColors.shadow().rgb() ||
        windowsToolImage.pixel(windowsToolSampleX, windowsToolButton.height() - expectedWindowsToolBorder) !=
            windowsToolColors.dark().rgb() ||
        windowsToolImage.pixel(windowsToolSampleX, windowsToolButton.height() - expectedWindowsToolBorder - 1) !=
            windowsToolColors.button().rgb()) {
        fprintf(stderr, "Windows tool button bevel does not match scaled width %d\n",
                expectedWindowsToolBorder);
        return 1;
    }
    unsigned long windowsToolImageHash = 1469598103934665603UL;
    bool windowsToolInk = false;
    for (int y = 0; y < windowsToolImage.height(); ++y) {
        for (int x = 0; x < windowsToolImage.width(); ++x) {
            const TQRgb pixel = windowsToolImage.pixel(x, y);
            if (pixel != background.rgb())
                windowsToolInk = true;
            windowsToolImageHash ^= pixel;
            windowsToolImageHash *= 1099511628211UL;
        }
    }
    if (!windowsToolInk) {
        fprintf(stderr, "Windows tool button produced no visible drawing\n");
        return 1;
    }

    printf("TQCommonStyle checkbox/radio/push/toolbutton passed at %.0f%%: checkbox=%dx%d radio=%dx%d push=%dx%d toolbutton=%dx%d pixels=%016lx; TQWindowsStyle toolbutton pixels=%016lx\n",
           factor * 100.0, indicator.width(), indicator.height(),
           radioIndicator.width(), radioIndicator.height(),
           pushRecommended.width(), pushRecommended.height(),
           toolRecommended.width(), toolRecommended.height(), toolImageHash,
           windowsToolImageHash);
    return 0;
}
