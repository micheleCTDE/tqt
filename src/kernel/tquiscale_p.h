/****************************************************************************
**
** Internal UI scale helper for TQt
**
** Copyright (C) 2026 Trinity Desktop Project
**
** This file is part of the TQt GUI Toolkit.
**
*****************************************************************************/

#ifndef TQUISCALE_P_H
#define TQUISCALE_P_H

#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <tqpointarray.h>

/*
  Experimental process-wide UI scale policy.

  TQT_UI_SCALE accepts only 1.0, 1.25, 1.5, 1.75, or 2.0.  Parsing is
  deliberately ASCII-only and independent of LC_NUMERIC and Xft.dpi.
  TQT_UI_SCALE_DISABLE disables the policy for this process when set to a
  non-empty value other than "0".  The environment is sampled once, on the
  TQt library initialization (normally process startup), and later changes
  have no effect; set it before starting the application.

  This private, header-only helper adds no exported TQt symbol.  Callers must
  pass only dimensions known to be scaleable; style sentinels, font-derived
  values, and values already adjusted for DPI need separate treatment.
*/
namespace TQUiScale
{
struct Configuration
{
    double factor;
};

static inline double parseFactor(const char *value)
{
    if (!value || !value[0])
        return 1.0;

    // Exact token matching avoids locale-sensitive numeric conversion.
    if (strcmp(value, "1.0") == 0 || strcmp(value, "1") == 0)
        return 1.0;
    if (strcmp(value, "1.25") == 0)
        return 1.25;
    if (strcmp(value, "1.5") == 0 || strcmp(value, "1.50") == 0)
        return 1.5;
    if (strcmp(value, "1.75") == 0)
        return 1.75;
    if (strcmp(value, "2.0") == 0 || strcmp(value, "2") == 0)
        return 2.0;
    return 1.0;
}

static inline Configuration readConfiguration()
{
    Configuration config;
    config.factor = 1.0;

    const char *disabled = getenv("TQT_UI_SCALE_DISABLE");
    if (disabled && disabled[0] && strcmp(disabled, "0") != 0)
        return config;

    config.factor = parseFactor(getenv("TQT_UI_SCALE"));
    return config;
}

// Internal linkage gives each including translation unit an immutable
// process-startup snapshot without adding an exported symbol.  The library
// currently includes this helper only from qcommonstyle.cpp.
static const Configuration processConfiguration = readConfiguration();

static inline double factor()
{
    return processConfiguration.factor;
}

static inline int scale(int value)
{
    const double scaleFactor = factor();
    if (scaleFactor == 1.0)
        return value;

    const long double scaled = (long double)value * scaleFactor;
    const long double rounded = scaled < 0.0L ? ceill(scaled - 0.5L) : floorl(scaled + 0.5L);
    if (rounded > (long double)INT_MAX)
        return INT_MAX;
    if (rounded < (long double)INT_MIN)
        return INT_MIN;
    return (int)rounded;
}

static inline void scalePoints(TQPointArray &points)
{
    if (factor() == 1.0)
        return;
    // The points must be offsets from the drawing origin. Scale them before
    // translating the array to absolute painter coordinates.
    for (uint i = 0; i < points.size(); ++i) {
        const TQPoint point = points.point(i);
        points.setPoint(i, scale(point.x()), scale(point.y()));
    }
}
}

#endif // TQUISCALE_P_H
