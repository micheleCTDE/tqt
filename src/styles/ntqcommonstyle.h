/****************************************************************************
**
** Definition of TQCommonStyle class
**
** Created : 980616
**
** Copyright (C) 1992-2008 Trolltech ASA.  All rights reserved.
**
** This file is part of the widgets module of the TQt GUI Toolkit.
**
** This file may be used under the terms of the GNU General
** Public License versions 2.0 or 3.0 as published by the Free
** Software Foundation and appearing in the files LICENSE.GPL2
** and LICENSE.GPL3 included in the packaging of this file.
** Alternatively you may (at your option) use any later version
** of the GNU General Public License if such license has been
** publicly approved by Trolltech ASA (or its successors, if any)
** and the KDE Free TQt Foundation.
**
** Please review the following information to ensure GNU General
** Public Licensing requirements will be met:
** http://trolltech.com/products/qt/licenses/licensing/opensource/.
** If you are unsure which license is appropriate for your use, please
** review the following information:
** http://trolltech.com/products/qt/licenses/licensing/licensingoverview
** or contact the sales department at sales@trolltech.com.
**
** This file may be used under the terms of the Q Public License as
** defined by Trolltech ASA and appearing in the file LICENSE.TQPL
** included in the packaging of this file.  Licensees holding valid TQt
** Commercial licenses may use this file in accordance with the TQt
** Commercial License Agreement provided with the Software.
**
** This file is provided "AS IS" with NO WARRANTY OF ANY KIND,
** INCLUDING THE WARRANTIES OF DESIGN, MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE. Trolltech reserves all rights not granted
** herein.
**
**********************************************************************/

#ifndef TQCOMMONSTYLE_H
#define TQCOMMONSTYLE_H

#ifndef QT_H
#include "ntqstyle.h"
#endif // QT_H

#ifndef QT_NO_STYLE

class Q_EXPORT TQCommonStyle: public TQStyle
{
    TQ_OBJECT

public:
    TQCommonStyle();
    ~TQCommonStyle();

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) void drawPrimitive( PrimitiveElement pe,
			TQPainter *p,
			const TQRect &r,
			const TQColorGroup &cg,
			SFlags flags = Style_Default,
			const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    void drawPrimitive( PrimitiveElement pe,
			TQPainter *p,
			TQStyleControlElementData ceData,
			ControlElementFlags elementFlags,
			const TQRect &r,
			const TQColorGroup &cg,
			SFlags flags = Style_Default,
			const TQStyleOption& = TQStyleOption::Default ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) void drawControl( ControlElement element,
			TQPainter *p,
			const TQWidget *widget,
			const TQRect &r,
			const TQColorGroup &cg,
			SFlags how = Style_Default,
			const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    void drawControl( ControlElement element,
			TQPainter *p,
			TQStyleControlElementData ceData,
			ControlElementFlags elementFlags,
			const TQRect &r,
			const TQColorGroup &cg,
			SFlags how = Style_Default,
			const TQStyleOption& = TQStyleOption::Default,
			const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) void drawControlMask( ControlElement element,
			TQPainter *p,
			const TQWidget *widget,
			const TQRect &r,
			const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    void drawControlMask( ControlElement element,
			TQPainter *p,
			TQStyleControlElementData ceData,
			ControlElementFlags elementFlags,
			const TQRect &r,
			const TQStyleOption& = TQStyleOption::Default,
			const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) TQRect subRect( SubRect r, const TQWidget *widget ) const;

    // New API
    TQRect subRect( SubRect r, const TQStyleControlElementData ceData, const ControlElementFlags elementFlags, const TQWidget *widget ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) void drawComplexControl( ComplexControl control,
			     TQPainter *p,
			     const TQWidget *widget,
			     const TQRect &r,
			     const TQColorGroup &cg,
			     SFlags how = Style_Default,
#ifdef Q_QDOC
			     SCFlags sub = SC_All,
#else
			     SCFlags sub = (uint)SC_All,
#endif
			     SCFlags subActive = SC_None,
			     const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    void drawComplexControl( ComplexControl control,
			     TQPainter *p,
			     TQStyleControlElementData ceData,
			     ControlElementFlags elementFlags,
			     const TQRect &r,
			     const TQColorGroup &cg,
			     SFlags how = Style_Default,
#ifdef Q_QDOC
			     SCFlags sub = SC_All,
#else
			     SCFlags sub = (uint)SC_All,
#endif
			     SCFlags subActive = SC_None,
			     const TQStyleOption& = TQStyleOption::Default,
			     const TQWidget *widget = 0 ) const;

   // Old API
    // DEPRECATED
    __attribute__ ((deprecated))  void drawComplexControlMask( ComplexControl control,
				 TQPainter *p,
				 const TQWidget *widget,
				 const TQRect &r,
				 const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    void drawComplexControlMask( ComplexControl control,
				 TQPainter *p,
				 const TQStyleControlElementData ceData,
				 const ControlElementFlags elementFlags,
				 const TQRect &r,
				 const TQStyleOption& = TQStyleOption::Default,
				 const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) TQRect querySubControlMetrics( ComplexControl control,
				  const TQWidget *widget,
				  SubControl sc,
				  const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    TQRect querySubControlMetrics( ComplexControl control,
				  TQStyleControlElementData ceData,
				  ControlElementFlags elementFlags,
				  SubControl sc,
				  const TQStyleOption& = TQStyleOption::Default,
				  const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) SubControl querySubControl( ComplexControl control,
				const TQWidget *widget,
				const TQPoint &pos,
				const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    SubControl querySubControl( ComplexControl control,
				TQStyleControlElementData ceData,
				ControlElementFlags elementFlags,
				const TQPoint &pos,
				const TQStyleOption& = TQStyleOption::Default,
				const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) int pixelMetric( PixelMetric m, const TQWidget *widget = 0 ) const;

    // New API
    int pixelMetric( PixelMetric m, TQStyleControlElementData ceData, ControlElementFlags elementFlags, const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) TQSize sizeFromContents( ContentsType s,
			    const TQWidget *widget,
			    const TQSize &contentsSize,
			    const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    TQSize sizeFromContents( ContentsType s,
			    TQStyleControlElementData ceData,
			    ControlElementFlags elementFlags,
			    const TQSize &contentsSize,
			    const TQStyleOption& = TQStyleOption::Default,
			    const TQWidget *widget = 0 ) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) int styleHint(StyleHint sh, const TQWidget *, const TQStyleOption &, TQStyleHintReturn *) const;

    // New API
    int styleHint(StyleHint sh, TQStyleControlElementData ceData, ControlElementFlags elementFlags, const TQStyleOption &, TQStyleHintReturn *, const TQWidget * w) const;

    // Old API
    // DEPRECATED
    __attribute__ ((deprecated)) TQPixmap stylePixmap( StylePixmap sp,
			 const TQWidget *widget = 0,
			 const TQStyleOption& = TQStyleOption::Default ) const;

    // New API
    TQPixmap stylePixmap( StylePixmap sp,
			 TQStyleControlElementData ceData,
			 ControlElementFlags elementFlags,
			 const TQStyleOption& = TQStyleOption::Default,
			 const TQWidget *widget = 0 ) const;


private:
    // Disabled copy constructor and operator=
#if defined(TQ_DISABLE_COPY)
    TQCommonStyle( const TQCommonStyle & );
    TQCommonStyle &operator=( const TQCommonStyle & );
#endif
};

Q_EXPORT TQStyleControlElementData populateControlElementDataFromWidget(const TQWidget* widget, const TQStyleOption& opt, bool populateReliantFields=true);
Q_EXPORT TQStyle::ControlElementFlags getControlElementFlagsForObject(const TQObject* object, TQStringList objectTypeList, const TQStyleOption& opt);

#endif // QT_NO_STYLE

#endif // TQCOMMONSTYLE_H
