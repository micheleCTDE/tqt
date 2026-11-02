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
#include <tqimage.h>
#include <tqpainter.h>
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
    void paint(TQPainter *p) { drawButton(p); }
};
class TestRadioButton : public TQRadioButton
{
public:
    TestRadioButton() : TQRadioButton((TQWidget *)0) {}
    bool accepts(const TQPoint &p) const { return hitButton(p); }
    void paint(TQPainter *p) { drawButton(p); }
};
class TestPushButton : public TQPushButton
{
public:
    TestPushButton() : TQPushButton((TQWidget *)0) {}
    bool accepts(const TQPoint &p) const { return hitButton(p); }
    void paint(TQPainter *p) { drawButton(p); }
};

struct Entry { const char *name; TQStyle *style; };
struct Sample { int w, h, gap, hintW, hintH, inkW, inkH, labelW, labelH, bevelW, bevelH; unsigned int hash; };
typedef std::map<std::string, Sample> Samples;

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

static bool captureIndicator(const Entry &e, bool radio, Sample &s)
{
    TQRect indicator, contents; TQPixmap pix;
    TQColor bg;
    if (radio) {
        TestRadioButton w; w.setStyle(e.style); w.setChecked(true); w.setText("Scale"); w.resize(w.sizeHint());
        s.w=e.style->pixelMetric(TQStyle::PM_ExclusiveIndicatorWidth,&w);
        s.h=e.style->pixelMetric(TQStyle::PM_ExclusiveIndicatorHeight,&w);
        indicator=e.style->subRect(TQStyle::SR_RadioButtonIndicator,&w);
        contents=e.style->subRect(TQStyle::SR_RadioButtonContents,&w);
        bg=w.colorGroup().background(); pix.resize(w.size()); pix.fill(bg);
        TQPainter p(&pix); w.paint(&p); p.end();
        if (!w.accepts(indicator.center()) || !w.accepts(contents.center()) || w.accepts(TQPoint(-1,-1)) || abs(indicator.center().y()-w.height()/2)>1) { fprintf(stderr,"%s hit fail rect=%d,%d %dx%d widget=%dx%d center=%d outside=%d\n",e.name,indicator.x(),indicator.y(),indicator.width(),indicator.height(),w.width(),w.height(),w.accepts(indicator.center()),w.accepts(TQPoint(-1,-1))); return false; }
    } else {
        TestCheckBox w; w.setStyle(e.style); w.setChecked(true); w.setText("Scale"); w.resize(w.sizeHint());
        s.w=e.style->pixelMetric(TQStyle::PM_IndicatorWidth,&w);
        s.h=e.style->pixelMetric(TQStyle::PM_IndicatorHeight,&w);
        indicator=e.style->subRect(TQStyle::SR_CheckBoxIndicator,&w);
        contents=e.style->subRect(TQStyle::SR_CheckBoxContents,&w);
        bg=w.colorGroup().background(); pix.resize(w.size()); pix.fill(bg);
        TQPainter p(&pix); w.paint(&p); p.end();
        if (!w.accepts(indicator.center()) || !w.accepts(contents.center()) || w.accepts(TQPoint(-1,-1)) || abs(indicator.center().y()-w.height()/2)>1) { fprintf(stderr,"%s hit fail rect=%d,%d %dx%d widget=%dx%d center=%d outside=%d\n",e.name,indicator.x(),indicator.y(),indicator.width(),indicator.height(),w.width(),w.height(),w.accepts(indicator.center()),w.accepts(TQPoint(-1,-1))); return false; }
    }
    if (indicator.width()!=s.w || indicator.height()!=s.h || indicator.isEmpty()) { fprintf(stderr,"%s metric rect mismatch metric=%dx%d rect=%dx%d empty=%d\n",e.name,s.w,s.h,indicator.width(),indicator.height(),indicator.isEmpty()); return false; }
    const TQImage im=pix.convertToImage(); inkBounds(im,bg,indicator,s.inkW,s.inkH); s.hash=hashImage(im);
    s.gap=contents.left()-indicator.right()-1;
    s.hintW=pix.width(); s.hintH=pix.height();
    TQPainter metricsPainter(&pix); s.labelW=metricsPainter.fontMetrics().width("Scale"); s.labelH=metricsPainter.fontMetrics().height(); metricsPainter.end();
    return s.inkW>0 && s.inkH>0;
}

static bool capturePush(const Entry &e, Sample &s)
{
    TestPushButton w; w.setStyle(e.style); w.setText("Scale"); w.resize(w.sizeHint());
    s.hintW=w.width(); s.hintH=w.height(); s.w=e.style->pixelMetric(TQStyle::PM_ButtonMargin,&w);
    TQPainter metricsPainter(&w); s.labelW=metricsPainter.fontMetrics().width("Scale"); s.labelH=metricsPainter.fontMetrics().height(); metricsPainter.end();
    if (!w.accepts(w.rect().center()) || w.accepts(TQPoint(-1,-1)) ||
        !w.accepts(TQPoint(0,w.height()/2)) || !w.accepts(TQPoint(w.width()-1,w.height()/2)) ||
        !w.accepts(TQPoint(w.width()/2,0)) || !w.accepts(TQPoint(w.width()/2,w.height()-1))) return false;
    TQPixmap pix(w.size()); const TQColor bg=w.colorGroup().background(); pix.fill(bg);
    TQPainter p(&pix); w.paint(&p); p.end(); const TQImage im=pix.convertToImage();
    inkBounds(im,bg,w.rect(),s.inkW,s.inkH); s.gap=0;
    s.h=0;
    s.hash=hashImage(im);

    // Probe the interior frame with a blank, fixed-size button so text glyphs
    // cannot be mistaken for bevel pixels. The first button-fill pixel along
    // the center axes marks the end of the painted bevel.
    TestPushButton frame; frame.setStyle(e.style); frame.resize(120,60);
    TQPixmap framePix(frame.size()); framePix.fill(frame.colorGroup().background());
    TQPainter fp(&framePix); frame.paint(&fp); fp.end();
    const TQImage frameImage=framePix.convertToImage();
    const unsigned int fill=frame.colorGroup().button().rgb();
    s.bevelW=0; s.bevelH=0;
    for(int x=frame.width()/2-1;x>=0;--x) {
        if(frameImage.pixel(x,frame.height()/2)!=fill) { s.bevelW=x+1; break; }
    }
    for(int y=frame.height()/2-1;y>=0;--y) {
        if(frameImage.pixel(frame.width()/2,y)!=fill) { s.bevelH=y+1; break; }
    }
    return s.inkW>0 && s.hintW>0 && s.hintH>0;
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
    if(argc!=3 || strcmp(argv[1],"baseline")) { fprintf(stderr,"baseline-only binary accepts baseline mode\n"); return 2; }
#endif
    if (!getenv("DISPLAY") || !getenv("DBUS_SESSION_BUS_ADDRESS") || getenv("SESSION_MANAGER") || getenv("DCOPSERVER") || getenv("ICEAUTHORITY") || !getenv("TDEHOME") || !getenv("XDG_RUNTIME_DIR")) {
        fprintf(stderr,"derived style test requires isolated X11/session variables\n"); return 2;
    }
    if(argc!=3 || (strcmp(argv[1],"baseline") && strcmp(argv[1],"verify"))) { fprintf(stderr,"usage: test baseline|verify file\n"); return 2; }
    const bool baseline=!strcmp(argv[1],"baseline"); const double factor=TQUiScale::factor();
    TQApplication app(argc,argv); TestCommonStyle common;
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
    FILE *out=baseline?fopen(argv[2],"w"):0;
    if(baseline && !out) return 2;
    if(!baseline) { FILE *in=fopen(argv[2],"r"); if(!in||!readSamples(in,base)){if(in)fclose(in);return 2;} fclose(in); }
    int failures=0;
    for(int i=0;i<n;++i) for(int kind=0;kind<3;++kind) {
        Sample s; memset(&s,0,sizeof(s)); const char *label=kind==0?"checkbox":kind==1?"radio":"push";
        const bool ok=kind==2?capturePush(styles[i],s):captureIndicator(styles[i],kind==1,s);
        const std::string key=std::string(styles[i].name)+"/"+label;
        if(!ok){fprintf(stderr,"%s: capture or hit-test failed\n",key.c_str());++failures;continue;}
        if(baseline){writeSample(out,styles[i],label,s);continue;}
        Samples::const_iterator it=base.find(key); if(it==base.end()){++failures;continue;} const Sample &b=it->second;
        bool pass=true;
        if(kind!=2) {
            pass=s.w==TQUiScale::scale(b.w)&&s.h==TQUiScale::scale(b.h)&&s.gap==TQUiScale::scale(b.gap+1)-1;
            pass=pass && s.hintW>=s.w+s.gap+1+s.labelW;
            pass=pass && s.hintH>=s.labelH && s.hintH>=s.h;
        } else {
            pass=s.w==TQUiScale::scale(b.w);
            pass=pass && s.hintW>=s.labelW+s.w+2;
            pass=pass && s.hintH>=s.labelH+s.w;
            if (!strcmp(styles[i].name,"TQCompactStyle")) {
                // Compact overrides drawPrimitive() without forwarding the
                // push-button bevel to TQWindowsStyle; only the font-derived
                // label is painted, so keep its pixel bounds unchanged.
                pass=pass && s.inkW==b.inkW && s.inkH==b.inkH;
            } else {
                pass=pass && s.inkW==s.hintW && s.inkH==s.hintH;
            }
            const bool inspectBevel = !strcmp(styles[i].name,"TQPlatinumStyle") ||
                                      !strcmp(styles[i].name,"TQSGIStyle");
            if (inspectBevel) {
                pass=pass && s.bevelW>0 && s.bevelH>0 && b.bevelW>0 && b.bevelH>0;
                pass=pass && abs(s.bevelW-TQUiScale::scale(b.bevelW))<=1;
                pass=pass && abs(s.bevelH-TQUiScale::scale(b.bevelH))<=1;
            }
        }
        if(factor==1.0) pass=pass&&s.hash==b.hash&&s.inkW==b.inkW&&s.inkH==b.inkH&&s.hintW==b.hintW&&s.hintH==b.hintH;
        else if(kind==2) pass=pass&&s.hintW>=b.hintW&&s.hintH>=b.hintH&&s.inkW>0;
        else pass=pass&&abs(s.inkW-TQUiScale::scale(b.inkW))<=3&&abs(s.inkH-TQUiScale::scale(b.inkH))<=3;
        if(!pass){fprintf(stderr,"%s %.0f%%: metric %dx%d gap %d hint %dx%d ink %dx%d bevel %dx%d; baseline %dx%d gap %d hint %dx%d ink %dx%d bevel %dx%d\n",key.c_str(),factor*100,s.w,s.h,s.gap,s.hintW,s.hintH,s.inkW,s.inkH,s.bevelW,s.bevelH,b.w,b.h,b.gap,b.hintW,b.hintH,b.inkW,b.inkH,b.bevelW,b.bevelH);++failures;}
    }
    if(out)fclose(out);
    if(failures)return 1;
    printf("concrete style matrix passed at %.0f%% for %d styles, checkbox/radio/push\n",factor*100,n); return 0;
}
