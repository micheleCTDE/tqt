/****************************************************************************
**
** HiDPI geometry, painting and interaction checks for TQScrollBar styles
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqcommonstyle.h>
#include <tqscrollbar.h>
#include <tqimage.h>
#include <tqpixmap.h>
#include <tqevent.h>
#include <tqstyle.h>
#ifndef TQT_HIDPI_BASELINE_ONLY
#include <tquiscale_p.h>
#else
namespace TQUiScale { static inline double factor() { return 1.0; } static inline int scale(int v) { return v; } }
#endif
#ifndef TQT_NO_STYLE_WINDOWS
#include <tqwindowsstyle.h>
#endif
#ifndef TQT_NO_STYLE_MOTIF
#include <tqmotifstyle.h>
#endif
#ifndef TQT_NO_STYLE_PLATINUM
#include <tqplatinumstyle.h>
#endif
#ifndef TQT_NO_STYLE_COMPACT
#include <tqcompactstyle.h>
#endif
#ifndef TQT_NO_STYLE_MOTIFPLUS
#include <tqmotifplusstyle.h>
#endif
#ifndef TQT_NO_STYLE_CDE
#include <tqcdestyle.h>
#endif
#ifndef TQT_NO_STYLE_SGI
#include <tqsgistyle.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class TestCommonStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
};

struct StyleEntry { const char *name; TQStyle *style; };
struct Rects { TQRect sub, add, subPage, addPage, slider, groove; };

static Rects metrics(TQScrollBar &bar)
{
    TQStyle &s = bar.style();
    Rects r;
    r.sub = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarSubLine);
    r.add = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarAddLine);
    r.subPage = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarSubPage);
    r.addPage = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarAddPage);
    r.slider = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarSlider);
    r.groove = s.querySubControlMetrics(TQStyle::CC_ScrollBar, &bar, TQStyle::SC_ScrollBarGroove);
    return r;
}

static bool inside(const TQRect &r, const TQRect &bounds)
{
    if (r.width() < 0 || r.height() < 0) return false;
    if (!r.isValid()) return true;
    return bounds.contains(r.topLeft()) && bounds.contains(r.bottomRight());
}

static unsigned int imageHash(const TQImage &im)
{
    unsigned int h = 2166136261U;
    for (int y=0; y<im.height(); ++y)
        for (int x=0; x<im.width(); ++x) { h ^= im.pixel(x,y); h *= 16777619U; }
    return h;
}

static void printRect(const TQRect &r)
{
    printf(" %d %d %d %d", r.x(), r.y(), r.width(), r.height());
}

static bool verifyCase(const StyleEntry &entry, TQt::Orientation orientation,
                       int length, int rangeKind, int positionKind, bool rtl)
{
    TQScrollBar bar(orientation, (TQWidget *)0);
    bar.setStyle(entry.style);
    if (rangeKind == 0) { bar.setRange(0, 0); bar.setPageStep(10); }
    else if (rangeKind == 1) { bar.setRange(0, 7); bar.setPageStep(2); }
    else { bar.setRange(-100000, 100000); bar.setPageStep(5000); }
    if (positionKind == 0) bar.setValue(bar.minValue());
    else if (positionKind == 1) bar.setValue(bar.minValue() + (bar.maxValue()-bar.minValue())/2);
    else bar.setValue(bar.maxValue());
    TQApplication::setReverseLayout(rtl);
    const int cross = 36;
    bar.resize(orientation == TQt::Horizontal ? length : cross,
               orientation == TQt::Horizontal ? cross : length);
    bar.show();
    tqApp->processEvents();

    const Rects r = metrics(bar);
    const TQRect bounds(0, 0, bar.width(), bar.height());
    bool strictGeometry = !strcmp(entry.name,"Windows") && TQUiScale::factor() != 1.0;
#ifdef TQT_HIDPI_BASELINE_ONLY
    strictGeometry = false; // Preserve the master measurements, including legacy short-bar defects.
#endif
    if (strictGeometry && (!inside(r.sub,bounds) || !inside(r.add,bounds) || !inside(r.subPage,bounds) ||
        !inside(r.addPage,bounds) || !inside(r.slider,bounds) || !inside(r.groove,bounds))) {
        fprintf(stderr,"%s invalid/out-of-bounds geometry orient=%d length=%d range=%d pos=%d\n",entry.name,(int)orientation,length,rangeKind,positionKind);
        fprintf(stderr,"  bounds=%d,%d %dx%d sub=%d,%d %dx%d add=%d,%d %dx%d subpage=%d,%d %dx%d addpage=%d,%d %dx%d slider=%d,%d %dx%d groove=%d,%d %dx%d\n",
            bounds.x(),bounds.y(),bounds.width(),bounds.height(),r.sub.x(),r.sub.y(),r.sub.width(),r.sub.height(),
            r.add.x(),r.add.y(),r.add.width(),r.add.height(),r.subPage.x(),r.subPage.y(),r.subPage.width(),r.subPage.height(),
            r.addPage.x(),r.addPage.y(),r.addPage.width(),r.addPage.height(),r.slider.x(),r.slider.y(),r.slider.width(),r.slider.height(),
            r.groove.x(),r.groove.y(),r.groove.width(),r.groove.height());
        return false;
    }
    if (strictGeometry && r.slider.isValid() && r.groove.isValid() &&
        (!r.groove.contains(r.slider.topLeft()) || !r.groove.contains(r.slider.bottomRight()))) {
        fprintf(stderr,"%s slider escapes groove\n",entry.name); return false;
    }
    const TQStyle::SubControl controls[] = { TQStyle::SC_ScrollBarSubLine, TQStyle::SC_ScrollBarAddLine,
        TQStyle::SC_ScrollBarSubPage, TQStyle::SC_ScrollBarAddPage, TQStyle::SC_ScrollBarSlider };
    const TQRect rects[] = { r.sub, r.add, r.subPage, r.addPage, r.slider };
    if (strictGeometry) {
        for (unsigned i=0;i<sizeof(rects)/sizeof(rects[0]);++i)
            for (unsigned j=i+1;j<sizeof(rects)/sizeof(rects[0]);++j)
                if (rects[i].isValid() && rects[j].isValid() && rects[i].intersects(rects[j])) {
                    fprintf(stderr,"Windows scrollbar interactive subcontrols overlap\n"); return false;
                }
    }
    for (unsigned i=0; i<sizeof(controls)/sizeof(controls[0]); ++i) {
        if (strictGeometry && rects[i].isValid() && inside(rects[i],bounds) &&
            bar.style().querySubControl(TQStyle::CC_ScrollBar, &bar, rects[i].center()) != controls[i]) {
            fprintf(stderr,"%s hit-test mismatch for subcontrol %u\n",entry.name,(unsigned)controls[i]); return false;
        }
    }
    const TQSize hint=bar.sizeHint();
    const int extent=bar.style().pixelMetric(TQStyle::PM_ScrollBarExtent,&bar);
    const int sliderMin=bar.style().pixelMetric(TQStyle::PM_ScrollBarSliderMin,&bar);
    if (!strcmp(entry.name,"Windows")) {
        const double factor=TQUiScale::factor();
        const int expectedExtent=(int)(16*factor+0.5);
        const int expectedSliderMin=(int)(9*factor+0.5);
        const int expectedLength=(int)(30*factor+0.5);
        if (extent!=expectedExtent || sliderMin!=expectedSliderMin ||
            (orientation==TQt::Horizontal ? hint.width() : hint.height())!=expectedLength) {
            fprintf(stderr,"Windows scrollbar fixed dimensions do not match UI scale %.2f\n",factor); return false;
        }
    }
    TQPixmap pix=TQPixmap::grabWidget(&bar);
    const unsigned int hash=imageHash(pix.convertToImage());
    printf("%s %c %d %d %d %d %d %d %d %d",entry.name,orientation==TQt::Horizontal?'H':'V',length,rangeKind,positionKind,rtl?1:0,hint.width(),hint.height(),extent,sliderMin);
    printRect(r.sub); printRect(r.add); printRect(r.subPage); printRect(r.addPage); printRect(r.slider); printRect(r.groove);
    printf(" %u\n",hash);
    return true;
}

static bool clickAndCheck(TQScrollBar &bar, const TQRect &rect, int expected)
{
    if (!rect.isValid()) return false;
    const TQPoint point=rect.center();
    TQMouseEvent press(TQEvent::MouseButtonPress,point,TQt::LeftButton,TQt::NoButton);
    tqApp->sendEvent(&bar,&press);
    TQMouseEvent release(TQEvent::MouseButtonRelease,point,TQt::LeftButton,TQt::LeftButton);
    tqApp->sendEvent(&bar,&release);
    tqApp->processEvents();
    return bar.value()==expected;
}

static bool verifyLineAction(const StyleEntry &entry, TQt::Orientation orientation)
{
    TQScrollBar bar(orientation, (TQWidget *)0);
    bar.setStyle(entry.style); bar.setRange(0,100); bar.setPageStep(10); bar.setLineStep(1); bar.setValue(50);
    bar.resize(orientation==TQt::Horizontal?160:36,orientation==TQt::Horizontal?36:160);
    bar.show(); tqApp->processEvents();
    Rects r=metrics(bar);
    if (!clickAndCheck(bar,r.sub,49)) {
        fprintf(stderr,"%s previous-line button did not decrement by lineStep\n",entry.name); return false;
    }
    r=metrics(bar);
    if (!clickAndCheck(bar,r.add,50)) {
        fprintf(stderr,"%s next-line button did not increment by lineStep\n",entry.name); return false;
    }
    return true;
}

static TQPoint axisPoint(TQt::Orientation orientation, int position, int cross)
{
    return orientation==TQt::Horizontal ? TQPoint(position,cross) : TQPoint(cross,position);
}

static bool verifyPageAndDrag(const StyleEntry &entry, TQt::Orientation orientation, bool rtl)
{
    if (strcmp(entry.name,"Windows")) return true;
    TQApplication::setReverseLayout(rtl);
    TQScrollBar line(orientation,(TQWidget *)0);
    line.setStyle(entry.style); line.setRange(0,100); line.setPageStep(10); line.setLineStep(1); line.setValue(50);
    line.resize(orientation==TQt::Horizontal?240:36,orientation==TQt::Horizontal?36:240);
    line.show(); tqApp->processEvents();
    Rects lineRects=metrics(line);
    if (!clickAndCheck(line,lineRects.sub,49)) {
        fprintf(stderr,"Windows previous-line click direction failed rtl=%d\n",rtl); return false;
    }
    lineRects=metrics(line);
    if (!clickAndCheck(line,lineRects.add,50)) {
        fprintf(stderr,"Windows next-line click direction failed rtl=%d\n",rtl); return false;
    }

    TQScrollBar bar(orientation,(TQWidget *)0);
    bar.setStyle(entry.style); bar.setRange(0,1000); bar.setPageStep(100); bar.setLineStep(10); bar.setValue(500);
    bar.resize(orientation==TQt::Horizontal?240:36,orientation==TQt::Horizontal?36:240);
    bar.show(); tqApp->processEvents();
    Rects r=metrics(bar);
    if (!r.subPage.isValid() || !clickAndCheck(bar,r.subPage,400)) {
        fprintf(stderr,"Windows previous-page click failed orientation=%d rtl=%d\n",(int)orientation,rtl); return false;
    }
    r=metrics(bar);
    if (!r.addPage.isValid() || !clickAndCheck(bar,r.addPage,500)) {
        fprintf(stderr,"Windows next-page click failed orientation=%d rtl=%d\n",(int)orientation,rtl); return false;
    }

    for (int target=0;target<2;++target) {
        TQScrollBar drag(orientation,(TQWidget *)0);
        drag.setStyle(entry.style); drag.setRange(100,900); drag.setPageStep(100); drag.setValue(500);
        drag.resize(orientation==TQt::Horizontal?240:36,orientation==TQt::Horizontal?36:240);
        drag.show(); tqApp->processEvents();
        r=metrics(drag);
        const int sliderStart=orientation==TQt::Horizontal?r.slider.x():r.slider.y();
        const int sliderLength=orientation==TQt::Horizontal?r.slider.width():r.slider.height();
        const int grooveStart=orientation==TQt::Horizontal?r.groove.x():r.groove.y();
        const int grooveLength=orientation==TQt::Horizontal?r.groove.width():r.groove.height();
        if (!r.slider.isValid() || !r.groove.isValid()) return false;
        const TQPoint start=r.slider.center();
        const int clickOffset=(orientation==TQt::Horizontal?start.x():start.y())-sliderStart;
        TQMouseEvent press(TQEvent::MouseButtonPress,start,TQt::LeftButton,TQt::NoButton);
        tqApp->sendEvent(&drag,&press);
        if (!drag.draggingSlider()) { fprintf(stderr,"Windows scrollbar did not enter slider-drag state\n"); return false; }
        const int maxStart=grooveStart+grooveLength-sliderLength;
        const int finalStart=target?maxStart:grooveStart;
        const int finalAxis=finalStart+clickOffset;
        const TQPoint finish=axisPoint(orientation,finalAxis,orientation==TQt::Horizontal?start.y():start.x());
        TQMouseEvent move(TQEvent::MouseMove,finish,TQt::NoButton,TQt::LeftButton);
        tqApp->sendEvent(&drag,&move);
        TQMouseEvent release(TQEvent::MouseButtonRelease,finish,TQt::LeftButton,TQt::LeftButton);
        tqApp->sendEvent(&drag,&release);
        tqApp->processEvents();
        const int expected=target?900:100;
        if (drag.value()!=expected || drag.draggingSlider()) {
            fprintf(stderr,"Windows slider drag ended at %d, expected %d orient=%d rtl=%d\n",drag.value(),expected,(int)orientation,rtl); return false;
        }
    }
    return true;
}

static bool verifyShortInteractions(const StyleEntry &entry, TQt::Orientation orientation, int length, bool rtl)
{
    if (strcmp(entry.name,"Windows")) return true;
    TQApplication::setReverseLayout(rtl);
    TQScrollBar bar(orientation,(TQWidget *)0);
    bar.setStyle(entry.style); bar.setRange(0,100); bar.setPageStep(10); bar.setLineStep(1); bar.setValue(50);
    bar.resize(orientation==TQt::Horizontal?length:36,orientation==TQt::Horizontal?36:length);
    bar.show(); tqApp->processEvents();
    Rects r=metrics(bar);
    const TQRect bounds(0,0,bar.width(),bar.height());
    for (int y=0;y<bar.height();++y) for(int x=0;x<bar.width();++x) {
        const TQStyle::SubControl hit=bar.style().querySubControl(TQStyle::CC_ScrollBar,&bar,TQPoint(x,y));
        if (hit==TQStyle::SC_ScrollBarSubPage && !r.subPage.isValid()) return false;
        if (hit==TQStyle::SC_ScrollBarAddPage && !r.addPage.isValid()) return false;
        if (hit==TQStyle::SC_ScrollBarSlider && !r.slider.isValid()) return false;
        if (hit!=TQStyle::SC_None && hit!=TQStyle::SC_ScrollBarGroove) {
            const TQRect *hitRect=hit==TQStyle::SC_ScrollBarSubLine?&r.sub:
                hit==TQStyle::SC_ScrollBarAddLine?&r.add:
                hit==TQStyle::SC_ScrollBarSubPage?&r.subPage:
                hit==TQStyle::SC_ScrollBarAddPage?&r.addPage:&r.slider;
            if (!hitRect->isValid() || !bounds.contains(TQPoint(x,y)) || !hitRect->contains(TQPoint(x,y))) return false;
        }
    }
    if (!clickAndCheck(bar,r.sub,49)) return false;
    r=metrics(bar);
    if (!clickAndCheck(bar,r.add,50)) return false;
    return true;
}

static bool verifyGlobalStrut(const StyleEntry &entry)
{
    if (strcmp(entry.name,"Windows")) return true;
    TQApplication::setGlobalStrut(TQSize(24,12));
    const int scaledBase=(int)(16*TQUiScale::factor()+0.5);
    for (int o=0;o<2;++o) {
        const TQt::Orientation orientation=o==0?TQt::Horizontal:TQt::Vertical;
        TQScrollBar bar(orientation,(TQWidget *)0);
        bar.setStyle(entry.style); bar.resize(160,36);
        const int strut=orientation==TQt::Horizontal?12:24;
        const int expected=TQMAX(scaledBase,strut);
        if (bar.style().pixelMetric(TQStyle::PM_ScrollBarExtent,&bar)!=expected) {
            fprintf(stderr,"Windows globalStrut was not treated as an absolute minimum\n");
            TQApplication::setGlobalStrut(TQSize(0,0));
            return false;
        }
    }
    TQApplication::setGlobalStrut(TQSize(0,0));
    return true;
}

int main(int argc, char **argv)
{
    if (!getenv("DISPLAY") || !getenv("DBUS_SESSION_BUS_ADDRESS") || getenv("SESSION_MANAGER") ||
        getenv("DCOPSERVER") || getenv("ICEAUTHORITY") || !getenv("TDEHOME") || !getenv("XDG_RUNTIME_DIR")) {
        fprintf(stderr,"scrollbar test requires isolated X11/session variables\n"); return 2;
    }
    TQApplication app(argc,argv);
    TestCommonStyle common;
#ifndef TQT_NO_STYLE_WINDOWS
    TQWindowsStyle windows;
#endif
#ifndef TQT_NO_STYLE_MOTIF
    TQMotifStyle motif;
#endif
#ifndef TQT_NO_STYLE_PLATINUM
    TQPlatinumStyle platinum;
#endif
#ifndef TQT_NO_STYLE_COMPACT
    TQCompactStyle compact;
#endif
#ifndef TQT_NO_STYLE_MOTIFPLUS
    TQMotifPlusStyle motifPlus;
#endif
#ifndef TQT_NO_STYLE_CDE
    TQCDEStyle cde;
#endif
#ifndef TQT_NO_STYLE_SGI
    TQSGIStyle sgi;
#endif
    StyleEntry styles[] = {
        {"Common",&common},
#ifndef TQT_NO_STYLE_WINDOWS
        {"Windows",&windows},
#endif
#ifndef TQT_NO_STYLE_MOTIF
        {"Motif",&motif},
#endif
#ifndef TQT_NO_STYLE_PLATINUM
        {"Platinum",&platinum},
#endif
#ifndef TQT_NO_STYLE_COMPACT
        {"Compact",&compact},
#endif
#ifndef TQT_NO_STYLE_MOTIFPLUS
        {"MotifPlus",&motifPlus},
#endif
#ifndef TQT_NO_STYLE_CDE
        {"CDE",&cde},
#endif
#ifndef TQT_NO_STYLE_SGI
        {"SGI",&sgi},
#endif
    };
    const int lengths[]={4,18,160,480};
    bool ok=true;
    const bool rtlValues[]={false,true};
    for (unsigned s=0;s<sizeof(styles)/sizeof(styles[0]);++s)
        for (int o=0;o<2;++o)
            for (unsigned l=0;l<sizeof(lengths)/sizeof(lengths[0]);++l)
                for (int range=0;range<3;++range)
                    for (int pos=0;pos<3;++pos)
                        for (int rtl=0;rtl<(o==0?2:1);++rtl)
                            ok = verifyCase(styles[s],o==0?TQt::Horizontal:TQt::Vertical,lengths[l],range,pos,rtlValues[rtl]) && ok;
    for (unsigned s=0;s<sizeof(styles)/sizeof(styles[0]);++s)
        for (int o=0;o<2;++o)
            ok=verifyLineAction(styles[s],o==0?TQt::Horizontal:TQt::Vertical) && ok;
    for (unsigned s=0;s<sizeof(styles)/sizeof(styles[0]);++s) {
        ok=verifyPageAndDrag(styles[s],TQt::Horizontal,false) && ok;
        ok=verifyPageAndDrag(styles[s],TQt::Horizontal,true) && ok;
        ok=verifyPageAndDrag(styles[s],TQt::Vertical,false) && ok;
        for (int l=0;l<2;++l) {
            ok=verifyShortInteractions(styles[s],TQt::Horizontal,l?18:4,false) && ok;
            ok=verifyShortInteractions(styles[s],TQt::Horizontal,l?18:4,true) && ok;
            ok=verifyShortInteractions(styles[s],TQt::Vertical,l?18:4,false) && ok;
        }
    }
    for (unsigned s=0;s<sizeof(styles)/sizeof(styles[0]);++s)
        ok=verifyGlobalStrut(styles[s]) && ok;
    return ok?0:1;
}
