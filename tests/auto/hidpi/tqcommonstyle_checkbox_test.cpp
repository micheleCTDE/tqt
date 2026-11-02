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
#include <tqpushbutton.h>
#include <tqradiobutton.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    if (!getenv("DISPLAY") || !getenv("DBUS_SESSION_BUS_ADDRESS") ||
        getenv("SESSION_MANAGER") || getenv("DCOPSERVER") || getenv("ICEAUTHORITY") ||
        !getenv("TDEHOME") || !getenv("XDG_RUNTIME_DIR")) {
        fprintf(stderr, "test environment is not isolated from the desktop session\n");
        return 2;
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

    printf("TQCommonStyle checkbox/radio/push passed at %.0f%%: checkbox=%dx%d radio=%dx%d push=%dx%d\n",
           factor * 100.0, indicator.width(), indicator.height(),
           radioIndicator.width(), radioIndicator.height(),
           pushRecommended.width(), pushRecommended.height());
    return 0;
}
