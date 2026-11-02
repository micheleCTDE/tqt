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

#include <tqapplication.h>
#include <tqpointarray.h>

/*
  Experimental process-wide UI scale policy.

  TQT_UI_SCALE accepts only 1.0, 1.25, 1.5, 1.75, or 2.0.  Parsing is
  deliberately ASCII-only and independent of LC_NUMERIC and Xft.dpi.
  TQT_UI_SCALE_DISABLE disables the policy for this process when set to a
  non-empty value other than "0".  The environment is sampled once, on the
  TQt library initialization (normally process startup), and later changes
  have no effect; set it before starting the application.

  This private adapter shares TQApplication's single process-wide policy.
  Callers must pass only dimensions known to be scaleable; style sentinels,
  font-derived values, and values already adjusted for DPI need separate
  treatment.
*/
namespace TQUiScale
{
static inline double factor()
{
    return TQApplication::uiScaleFactor();
}

static inline int scale(int value)
{
    return TQApplication::scaleUiDimension(value);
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
