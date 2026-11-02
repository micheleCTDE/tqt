/****************************************************************************
**
** Tests for the public TQt UI scale API
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqstring.h>

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>

static int failures = 0;

static void check(const char *name, int actual, int expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %d, expected %d\n", name, actual, expected);
        ++failures;
    }
}

static void checkFactor(const char *name, double actual, double expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %.17g, expected %.17g\n", name, actual, expected);
        ++failures;
    }
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "expected one test scenario\n");
        return 2;
    }

    const char *scenario = argv[1];
    if (strcmp(scenario, "default") == 0 || strcmp(scenario, "1.0") == 0 ||
        strcmp(scenario, "disabled") == 0 ||
        strcmp(scenario, "invalid") == 0) {
        checkFactor("fallback factor is 1.0", TQApplication::uiScaleFactor(), 1.0);
        check("fallback preserves exact integer", TQApplication::scaleUiDimension(-19), -19);
    } else if (strcmp(scenario, "1.25") == 0) {
        checkFactor("1.25 factor", TQApplication::uiScaleFactor(), 1.25);
        check("1.25 conversion", TQApplication::scaleUiDimension(8), 10);
        check("positive half rounds up", TQApplication::scaleUiDimension(2), 3);
        check("negative half rounds away from zero", TQApplication::scaleUiDimension(-2), -3);
        check("fraction below half rounds down", TQApplication::scaleUiDimension(1), 1);
        check("negative limit saturates", TQApplication::scaleUiDimension(INT_MIN), INT_MIN);
    } else if (strcmp(scenario, "1.5") == 0) {
        checkFactor("1.5 factor", TQApplication::uiScaleFactor(), 1.5);
        check("1.5 conversion", TQApplication::scaleUiDimension(8), 12);
        check("negative half rounds away from zero", TQApplication::scaleUiDimension(-1), -2);
    } else if (strcmp(scenario, "1.75") == 0) {
        checkFactor("1.75 factor", TQApplication::uiScaleFactor(), 1.75);
        check("1.75 conversion", TQApplication::scaleUiDimension(8), 14);
    } else if (strcmp(scenario, "2.0") == 0) {
        checkFactor("2.0 factor", TQApplication::uiScaleFactor(), 2.0);
        check("2.0 conversion", TQApplication::scaleUiDimension(8), 16);
        check("positive integer saturation", TQApplication::scaleUiDimension(INT_MAX), INT_MAX);
        check("negative integer saturation", TQApplication::scaleUiDimension(INT_MIN), INT_MIN);
    } else if (strcmp(scenario, "snapshot") == 0) {
        checkFactor("startup factor snapshot before TQApplication", TQApplication::uiScaleFactor(), 1.25);
        setenv("TQT_UI_SCALE", "2.0", 1);
        checkFactor("scale changes require process restart", TQApplication::uiScaleFactor(), 1.25);
        check("cached scale is used", TQApplication::scaleUiDimension(8), 10);
    } else if (strcmp(scenario, "locale") == 0) {
        if (!setlocale(LC_NUMERIC, "")) {
            fprintf(stderr, "could not activate requested LC_NUMERIC locale\n");
            return 2;
        }
        checkFactor("ASCII environment parsing under LC_NUMERIC", TQApplication::uiScaleFactor(), 1.25);
    } else {
        fprintf(stderr, "unknown test scenario: %s\n", scenario);
        return 2;
    }

    if (failures)
        return 1;

    if (TQString::fromLatin1("TQt").length() != 3) {
        fprintf(stderr, "TQt library smoke check failed\n");
        return 1;
    }

    printf("scenario %s passed (factor %.2f)\n", scenario, TQApplication::uiScaleFactor());
    return 0;
}
