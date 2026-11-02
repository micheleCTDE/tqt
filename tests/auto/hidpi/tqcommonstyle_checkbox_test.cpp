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

    printf("TQCommonStyle checkbox passed at %.0f%%: metric=%dx%d, sizeHint=%dx%d\n",
           factor * 100.0, indicator.width(), indicator.height(),
           recommended.width(), recommended.height());
    return 0;
}
