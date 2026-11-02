/****************************************************************************
**
** Tests for the internal TQt UI scale helper
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include "../../../src/kernel/tquiscale_p.h"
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
    if (TQString::fromLatin1("TQt").length() != 3) {
        fprintf(stderr, "TQt library smoke check failed\n");
        return 1;
    }

    if (argc != 2) {
        fprintf(stderr, "expected one test scenario\n");
        return 2;
    }

    const char *scenario = argv[1];
    if (strcmp(scenario, "default") == 0 || strcmp(scenario, "disabled") == 0 ||
        strcmp(scenario, "invalid") == 0) {
        checkFactor("fallback factor is 1.0", TQUiScale::factor(), 1.0);
        check("fallback preserves exact integer", TQUiScale::scale(-19), -19);
    } else if (strcmp(scenario, "1.25") == 0) {
        checkFactor("1.25 factor", TQUiScale::factor(), 1.25);
        check("1.25 conversion", TQUiScale::scale(8), 10);
        check("positive half rounds up", TQUiScale::scale(2), 3);
        check("negative half rounds away from zero", TQUiScale::scale(-2), -3);
        check("fraction below half rounds down", TQUiScale::scale(1), 1);
    } else if (strcmp(scenario, "1.5") == 0) {
        checkFactor("1.5 factor", TQUiScale::factor(), 1.5);
        check("1.5 conversion", TQUiScale::scale(8), 12);
    } else if (strcmp(scenario, "1.75") == 0) {
        checkFactor("1.75 factor", TQUiScale::factor(), 1.75);
        check("1.75 conversion", TQUiScale::scale(8), 14);
    } else if (strcmp(scenario, "2.0") == 0) {
        checkFactor("2.0 factor", TQUiScale::factor(), 2.0);
        check("2.0 conversion", TQUiScale::scale(8), 16);
        check("positive integer saturation", TQUiScale::scale(INT_MAX), INT_MAX);
        check("negative integer saturation", TQUiScale::scale(INT_MIN), INT_MIN);
    } else if (strcmp(scenario, "snapshot") == 0) {
        checkFactor("startup factor snapshot", TQUiScale::factor(), 1.25);
        setenv("TQT_UI_SCALE", "2.0", 1);
        checkFactor("scale changes require process restart", TQUiScale::factor(), 1.25);
        check("cached scale is used", TQUiScale::scale(8), 10);
    } else if (strcmp(scenario, "locale") == 0) {
        if (!setlocale(LC_NUMERIC, "")) {
            fprintf(stderr, "could not activate requested LC_NUMERIC locale\n");
            return 2;
        }
        checkFactor("ASCII decimal point under LC_NUMERIC", TQUiScale::parseFactor("1.25"), 1.25);
        checkFactor("comma decimal notation is rejected", TQUiScale::parseFactor("1,25"), 1.0);
    } else {
        fprintf(stderr, "unknown test scenario: %s\n", scenario);
        return 2;
    }

    if (failures)
        return 1;

    printf("scenario %s passed (factor %.2f)\n", scenario, TQUiScale::factor());
    return 0;
}
