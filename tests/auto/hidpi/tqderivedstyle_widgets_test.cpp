/****************************************************************************
**
** HiDPI checks for concrete TQt styles derived from TQCommonStyle
**
** Copyright (C) 2026 Trinity Desktop Project
**
*****************************************************************************/

#include <tqapplication.h>
#include <tqcheckbox.h>
#include <tqcommonstyle.h>
#include <tqcursor.h>
#include <tqdialog.h>
#include <tqevent.h>
#include <tqimage.h>
#include <tqpainter.h>
#include <tqpalette.h>
#include <tqpushbutton.h>
#include <tqradiobutton.h>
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
#include <map>
#include <string>
#include <unistd.h>

class TestCommonStyle : public TQCommonStyle
{
public:
    void polishPopupMenu(const TQStyleControlElementData &, ControlElementFlags, void *) {}
};

class TestCheckBox : public TQCheckBox
{
public:
    TestCheckBox() : TQCheckBox((TQWidget *)0) {}
    bool accepts(const TQPoint &p) const { return hitButton(p); }
};
class TestRadioButton : public TQRadioButton
{
public:
    TestRadioButton() : TQRadioButton((TQWidget *)0) {}
    bool accepts(const TQPoint &p) const { return hitButton(p); }
};
class TestPushButton : public TQPushButton
{
public:
    TestPushButton(TQWidget *parent) : TQPushButton(parent) {}
    bool accepts(const TQPoint &p) const { return hitButton(p); }
};

struct Entry { const char *name; TQStyle *style; };
struct Sample { int w, h, gap, hintW, hintH, inkW, inkH, labelW, labelH, bevelW, bevelH; unsigned int hash; };
typedef std::map<std::string, Sample> Samples;

static void applyScenario(TQWidget &w, const char *scenario, bool push, bool radio = false)
{
    const bool disabled = !strcmp(scenario, "disabled");
    const bool checked = !strcmp(scenario, "checked");
    w.setEnabled(!disabled);
    if (push) {
        TestPushButton *button = (TestPushButton *)&w;
        button->setAutoDefault(false);
        if (checked) { button->setToggleButton(true); button->setOn(true); }
        if (!strcmp(scenario, "default")) button->setDefault(true);
        if (!strcmp(scenario, "autodefault")) button->setAutoDefault(true);
    } else if (!strcmp(scenario, "checked")) {
        if (radio) ((TestRadioButton *)&w)->setChecked(true);
        else ((TestCheckBox *)&w)->setChecked(true);
    }

    if (!strcmp(scenario, "light") || !strcmp(scenario, "dark")) {
        const bool dark = !strcmp(scenario, "dark");
        const TQColor button = dark ? TQColor(64,64,64) : TQColor(220,220,220);
        const TQColor background = dark ? TQColor(32,32,32) : TQColor(248,248,248);
        w.setPalette(TQPalette(button, background));
    }
}

static bool prepareScenario(TQWidget &w, const char *scenario)
{
    if (w.parentWidget() && !w.parentWidget()->isVisible())
        w.parentWidget()->show();
    w.show();
    tqApp->processEvents();
    if (!strcmp(scenario, "hover")) {
        TQCursor::setPos(w.mapToGlobal(w.rect().center()));
        TQApplication::syncX();
        usleep(50000);
        tqApp->processEvents();
        return w.hasMouse();
    }
    if (!strcmp(scenario, "pressed")) {
        TQMouseEvent press(TQEvent::MouseButtonPress, w.rect().center(),
                          TQt::LeftButton, TQt::LeftButton);
        tqApp->sendEvent(&w, &press);
    }
    return true;
}

static unsigned int hashImage(const TQImage &im)
{
    unsigned int h = 2166136261U;
    for (int y = 0; y < im.height(); ++y)
        for (int x = 0; x < im.width(); ++x) { h ^= im.pixel(x,y); h *= 16777619U; }
    return h;
}

static void inkBounds(const TQImage &im, const TQColor &bg, const TQRect &clip, int &w, int &h)
{
    int l=clip.right()+1, t=clip.bottom()+1, r=clip.left()-1, b=clip.top()-1;
    for (int y=clip.top(); y<=clip.bottom(); ++y) for (int x=clip.left(); x<=clip.right(); ++x)
        if (im.pixel(x,y) != bg.rgb()) { if(x<l)l=x; if(x>r)r=x; if(y<t)t=y; if(y>b)b=y; }
    w = r < l ? 0 : r-l+1; h = b < t ? 0 : b-t+1;
}

static bool captureIndicator(const Entry &e, bool radio, Sample &s, const char *scenario)
{
    TQRect indicator, contents; TQPixmap pix;
    TQColor bg;
    if (radio) {
        TestRadioButton w; w.setStyle(e.style); w.setText("Scale"); applyScenario(w, scenario, false, true); w.resize(w.sizeHint());
        s.w=e.style->pixelMetric(TQStyle::PM_ExclusiveIndicatorWidth,&w);
        s.h=e.style->pixelMetric(TQStyle::PM_ExclusiveIndicatorHeight,&w);
        indicator=TQStyle::visualRect(e.style->subRect(TQStyle::SR_RadioButtonIndicator,&w),&w);
        contents=TQStyle::visualRect(e.style->subRect(TQStyle::SR_RadioButtonContents,&w),&w);
        bg=w.colorGroup().background(); if (!prepareScenario(w, scenario)) return false;
        pix=TQPixmap::grabWidget(&w);
        if (!w.accepts(indicator.center()) || !w.accepts(contents.center()) || w.accepts(TQPoint(-1,-1)) || abs(indicator.center().y()-w.height()/2)>1) { fprintf(stderr,"%s hit fail rect=%d,%d %dx%d widget=%dx%d center=%d outside=%d\n",e.name,indicator.x(),indicator.y(),indicator.width(),indicator.height(),w.width(),w.height(),w.accepts(indicator.center()),w.accepts(TQPoint(-1,-1))); return false; }
    } else {
        TestCheckBox w; w.setStyle(e.style); w.setText("Scale"); applyScenario(w, scenario, false); w.resize(w.sizeHint());
        s.w=e.style->pixelMetric(TQStyle::PM_IndicatorWidth,&w);
        s.h=e.style->pixelMetric(TQStyle::PM_IndicatorHeight,&w);
        indicator=TQStyle::visualRect(e.style->subRect(TQStyle::SR_CheckBoxIndicator,&w),&w);
        contents=TQStyle::visualRect(e.style->subRect(TQStyle::SR_CheckBoxContents,&w),&w);
        bg=w.colorGroup().background(); if (!prepareScenario(w, scenario)) return false;
        pix=TQPixmap::grabWidget(&w);
        if (!w.accepts(indicator.center()) || !w.accepts(contents.center()) || w.accepts(TQPoint(-1,-1)) || abs(indicator.center().y()-w.height()/2)>1) { fprintf(stderr,"%s hit fail rect=%d,%d %dx%d widget=%dx%d center=%d outside=%d\n",e.name,indicator.x(),indicator.y(),indicator.width(),indicator.height(),w.width(),w.height(),w.accepts(indicator.center()),w.accepts(TQPoint(-1,-1))); return false; }
    }
    if (indicator.width()!=s.w || indicator.height()!=s.h || indicator.isEmpty()) { fprintf(stderr,"%s metric rect mismatch metric=%dx%d rect=%dx%d empty=%d\n",e.name,s.w,s.h,indicator.width(),indicator.height(),indicator.isEmpty()); return false; }
    const TQImage im=pix.convertToImage(); inkBounds(im,bg,indicator,s.inkW,s.inkH); s.hash=hashImage(im);
    s.gap=contents.left()>indicator.right()
        ? contents.left()-indicator.right()-1 : indicator.left()-contents.right()-1;
    s.hintW=pix.width(); s.hintH=pix.height();
    TQPainter metricsPainter(&pix); s.labelW=metricsPainter.fontMetrics().width("Scale"); s.labelH=metricsPainter.fontMetrics().height(); metricsPainter.end();
    return true;
}

static bool capturePush(const Entry &e, Sample &s, const char *scenario)
{
    TQDialog dialog;
    TestPushButton w(&dialog); w.setStyle(e.style); w.setText("Scale"); applyScenario(w, scenario, true); w.resize(w.sizeHint()); w.move(10,10);
    s.hintW=w.width(); s.hintH=w.height(); s.w=e.style->pixelMetric(TQStyle::PM_ButtonMargin,&w);
    TQPainter metricsPainter(&w); s.labelW=metricsPainter.fontMetrics().width("Scale"); s.labelH=metricsPainter.fontMetrics().height(); metricsPainter.end();
    if (!w.accepts(w.rect().center()) || w.accepts(TQPoint(-1,-1)) ||
        !w.accepts(TQPoint(0,w.height()/2)) || !w.accepts(TQPoint(w.width()-1,w.height()/2)) ||
        !w.accepts(TQPoint(w.width()/2,0)) || !w.accepts(TQPoint(w.width()/2,w.height()-1))) return false;
    const TQColor bg=w.colorGroup().background(); if (!prepareScenario(w, scenario)) return false;
    TQPixmap pix=TQPixmap::grabWidget(&w); const TQImage im=pix.convertToImage();
    inkBounds(im,bg,w.rect(),s.inkW,s.inkH); s.gap=0;
    s.h=0;
    s.hash=hashImage(im);

    // Probe the interior frame with a blank, fixed-size button so text glyphs
    // cannot be mistaken for bevel pixels. The longest center-axis run in the
    // button fill identifies the interior after the bevel.
    TQDialog frameDialog;
    TestPushButton frame(&frameDialog); frame.setStyle(e.style); frame.setAutoDefault(false); frame.resize(120,60); frame.move(10,10);
    frameDialog.move(400,100);
    frameDialog.show(); frame.show(); tqApp->processEvents();
    TQPixmap framePix=TQPixmap::grabWidget(&frame);
    const TQImage frameImage=framePix.convertToImage();
    const unsigned int fill=frame.colorGroup().button().rgb();
    s.bevelW=0; s.bevelH=0;
    int runStart=0, runLength=0, bestLength=0;
    for(int x=0;x<=frame.width()/2;++x) {
        if(x<frame.width()/2 && frameImage.pixel(x,frame.height()/2)==fill) {
            if(!runLength) runStart=x;
            ++runLength;
        } else {
            if(runLength>bestLength) { bestLength=runLength; s.bevelW=runStart; }
            runLength=0;
        }
    }
    runLength=0; bestLength=0;
    for(int y=0;y<=frame.height()/2;++y) {
        if(y<frame.height()/2 && frameImage.pixel(frame.width()/2,y)==fill) {
            if(!runLength) runStart=y;
            ++runLength;
        } else {
            if(runLength>bestLength) { bestLength=runLength; s.bevelH=runStart; }
            runLength=0;
        }
    }
    return s.hintW>0 && s.hintH>0;
}

static bool readSamples(FILE *f, Samples &samples)
{
    char name[128], kind[32]; Sample s;
    while (fscanf(f,"%127s %31s %d %d %d %d %d %d %d %d %d %d %d %u",name,kind,&s.w,&s.h,&s.gap,&s.hintW,&s.hintH,&s.inkW,&s.inkH,&s.labelW,&s.labelH,&s.bevelW,&s.bevelH,&s.hash)==14)
        samples[std::string(name)+"/"+kind]=s;
    return !samples.empty();
}
static void writeSample(FILE *f,const Entry &e,const char *kind,const Sample &s)
{ fprintf(f,"%s %s %d %d %d %d %d %d %d %d %d %d %d %u\n",e.name,kind,s.w,s.h,s.gap,s.hintW,s.hintH,s.inkW,s.inkH,s.labelW,s.labelH,s.bevelW,s.bevelH,s.hash); }

int main(int argc,char **argv)
{
#ifdef TQT_HIDPI_BASELINE_ONLY
    if(argc!=4 || strcmp(argv[1],"baseline")) { fprintf(stderr,"baseline-only binary accepts baseline mode, scenario and file\n"); return 2; }
#endif
    if (!getenv("DISPLAY") || !getenv("DBUS_SESSION_BUS_ADDRESS") || getenv("SESSION_MANAGER") || getenv("DCOPSERVER") || getenv("ICEAUTHORITY") || !getenv("TDEHOME") || !getenv("XDG_RUNTIME_DIR")) {
        fprintf(stderr,"derived style test requires isolated X11/session variables\n"); return 2;
    }
    if(argc!=4 || (strcmp(argv[1],"baseline") && strcmp(argv[1],"verify"))) { fprintf(stderr,"usage: test baseline|verify scenario file\n"); return 2; }
    const bool baseline=!strcmp(argv[1],"baseline"); const char *scenario=argv[2];
    const bool rtl=!strcmp(scenario,"rtl");
    const double factor=TQUiScale::factor();
    TQApplication app(argc,argv); TQApplication::setReverseLayout(rtl); TestCommonStyle common;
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
    Entry styles[]={
        {"TQCommonStyle",&common},
#ifndef TQT_NO_STYLE_WINDOWS
        {"TQWindowsStyle",&windows},
#endif
#ifndef TQT_NO_STYLE_MOTIF
        {"TQMotifStyle",&motif},
#endif
#ifndef TQT_NO_STYLE_PLATINUM
        {"TQPlatinumStyle",&platinum},
#endif
#ifndef TQT_NO_STYLE_COMPACT
        {"TQCompactStyle",&compact},
#endif
#ifndef TQT_NO_STYLE_MOTIFPLUS
        {"TQMotifPlusStyle",&motifPlus},
#endif
#ifndef TQT_NO_STYLE_CDE
        {"TQCDEStyle",&cde},
#endif
#ifndef TQT_NO_STYLE_SGI
        {"TQSGIStyle",&sgi},
#endif
    };
    const int n=sizeof(styles)/sizeof(styles[0]); Samples base;
    FILE *out=baseline?fopen(argv[3],"w"):0;
    if(baseline && !out) return 2;
    if(!baseline) { FILE *in=fopen(argv[3],"r"); if(!in||!readSamples(in,base)){if(in)fclose(in);return 2;} fclose(in); }
    int failures=0;
    for(int i=0;i<n;++i) for(int kind=0;kind<3;++kind) {
        Sample s; memset(&s,0,sizeof(s));
        const char *component=kind==0?"checkbox":kind==1?"radio":"push";
        const bool applicable = kind==2 || (strcmp(scenario,"default") && strcmp(scenario,"autodefault"));
        if (!applicable) continue;
        const bool ok=kind==2?capturePush(styles[i],s,scenario):captureIndicator(styles[i],kind==1,s,scenario);
        const std::string label=std::string(component)+"_"+scenario;
        const std::string key=std::string(styles[i].name)+"/"+label;
        if(!ok){fprintf(stderr,"%s: capture or hit-test failed\n",key.c_str());++failures;continue;}
        if(baseline){writeSample(out,styles[i],label.c_str(),s);continue;}
        Samples::const_iterator it=base.find(key); if(it==base.end()){++failures;continue;} const Sample &b=it->second;
        bool pass=true;
        if(kind!=2) {
            pass=s.w==TQUiScale::scale(b.w)&&s.h==TQUiScale::scale(b.h)&&s.gap==TQUiScale::scale(b.gap+1)-1;
            pass=pass && s.hintW>=s.w+s.gap+1+s.labelW;
            pass=pass && s.hintH>=s.labelH && s.hintH>=s.h;
            if (b.inkW==0 || b.inkH==0) {
                // Some style/palette combinations paint no pixels distinct
                // from the widget background; retain the master observation.
                pass=pass && s.inkW==b.inkW && s.inkH==b.inkH;
            } else if (!strcmp(styles[i].name,"TQCompactStyle")) {
                // Windows-style outline rasterization can occupy one fewer
                // pixel than the rounded logical indicator size.
                pass=pass && abs(s.inkW-TQUiScale::scale(b.inkW))<=1 &&
                     abs(s.inkH-TQUiScale::scale(b.inkH))<=1;
            } else {
                pass=pass && s.inkW>0 && s.inkH>0;
            }
        } else {
            pass=s.w==TQUiScale::scale(b.w);
            pass=pass && s.hintW>=s.labelW+s.w+2;
            pass=pass && s.hintH>=s.labelH+s.w;
            pass=pass && s.inkW>0 && s.inkH>0;
            const bool inspectBevel = !strcmp(styles[i].name,"TQPlatinumStyle") ||
                                      !strcmp(styles[i].name,"TQSGIStyle");
            if (inspectBevel) {
                if (b.bevelW>0 && b.bevelH>0) {
                    pass=pass && s.bevelW>0 && s.bevelH>0;
                    pass=pass && abs(s.bevelW-TQUiScale::scale(b.bevelW))<=1;
                    pass=pass && abs(s.bevelH-TQUiScale::scale(b.bevelH))<=1;
                } else {
                    // Some state/palette combinations have no exact Button
                    // fill run on the center axes; compare that observation.
                    pass=pass && s.bevelW==b.bevelW && s.bevelH==b.bevelH;
                }
            }
        }
        if(factor==1.0) pass=pass&&s.hash==b.hash&&s.inkW==b.inkW&&s.inkH==b.inkH&&s.hintW==b.hintW&&s.hintH==b.hintH;
        else if(kind==2) pass=pass&&s.hintW>=b.hintW&&s.hintH>=b.hintH&&s.inkW>=b.inkW&&s.inkH>=b.inkH;
        else if (kind!=2 && (b.inkW==0 || b.inkH==0)) pass=pass&&s.inkW==b.inkW&&s.inkH==b.inkH;
        else if (kind!=2 && strcmp(styles[i].name,"TQCompactStyle"))
            pass=pass&&abs(s.inkW-TQUiScale::scale(b.inkW))<=3&&abs(s.inkH-TQUiScale::scale(b.inkH))<=3;
        if(!pass){fprintf(stderr,"%s %.0f%%: metric %dx%d gap %d hint %dx%d ink %dx%d bevel %dx%d hash %u; baseline %dx%d gap %d hint %dx%d ink %dx%d bevel %dx%d hash %u\n",key.c_str(),factor*100,s.w,s.h,s.gap,s.hintW,s.hintH,s.inkW,s.inkH,s.bevelW,s.bevelH,s.hash,b.w,b.h,b.gap,b.hintW,b.hintH,b.inkW,b.inkH,b.bevelW,b.bevelH,b.hash);++failures;}
    }
    if(out)fclose(out);
    if(failures)return 1;
    printf("concrete style matrix passed at %.0f%% for %d styles, checkbox/radio/push\n",factor*100,n); return 0;
}
