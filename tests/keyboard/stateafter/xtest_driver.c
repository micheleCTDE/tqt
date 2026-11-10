/* Copyright (C) 2026 Trinity Desktop Project
 * Distributed under the terms of the GNU General Public License version 2 or later.
 */
#define _DEFAULT_SOURCE
#include <X11/Xlib.h>
#include <X11/XKBlib.h>
#include <X11/keysym.h>
#include <X11/extensions/XTest.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static KeyCode code(Display *d, char k) { return XKeysymToKeycode(d, k == 'L' ? XK_Control_L : k == 'R' ? XK_Control_R : k == 'A' ? XK_Alt_L : k == 'a' ? XK_a : XK_Shift_L); }
static int server_mods(Display *d) { XkbStateRec s; return XkbGetState(d, XkbUseCoreKbd, &s) == Success ? s.mods : -1; }
static void inject(Display *d, KeyCode kc, int down, int waitms) {
    XTestFakeKeyEvent(d, kc, down, CurrentTime); XSync(d, False);
    fprintf(stderr, "DRIVER_XTEST %c keycode=%u server_mods=0x%x\n", down ? '+' : '-', kc, server_mods(d)); fflush(stderr);
    if (waitms) usleep(waitms * 1000);
}
static int map_control_l_only(Display *d) {
    XModifierKeymap *m = XGetModifierMapping(d); if (!m) return 0;
    KeyCode l = code(d, 'L'), r = code(d, 'R');
    int base = 2 * m->max_keypermod;
    for (int i=0;i<m->max_keypermod;i++) {
        if (m->modifiermap[base+i] == l || m->modifiermap[base+i] == r) m->modifiermap[base+i] = 0;
    }
    m->modifiermap[base] = l;
    int s = XSetModifierMapping(d, m);
    XFreeModifiermap(m); XSync(d, False);
    fprintf(stderr, "DRIVER_MAP control_L=%u control_R=%u result=%d\n", l, r, s); fflush(stderr);
    return s == MappingSuccess;
}
static int unmap_control(Display *d) {
    XModifierKeymap *m=XGetModifierMapping(d); if(!m) return 0;
    int base=2*m->max_keypermod;
    for(int i=0;i<m->max_keypermod;i++) m->modifiermap[base+i]=0;
    int s=XSetModifierMapping(d,m); XFreeModifiermap(m); XSync(d,False);
    fprintf(stderr,"DRIVER_MAP Control unmapped result=%d\n",s); fflush(stderr);
    return s==MappingSuccess;
}
static int remap_alt_to_mod3(Display *d) {
    XModifierKeymap *m = XGetModifierMapping(d); if (!m) return 0;
    int mincode,maxcode; XDisplayKeycodes(d,&mincode,&maxcode);
    KeyCode alts[16]; int nalt=0;
    for(int k=mincode;k<=maxcode && nalt<16;k++) {
        KeySym s=XkbKeycodeToKeysym(d,(KeyCode)k,0,0);
        if(s==XK_Alt_L || s==XK_Alt_R) alts[nalt++]=(KeyCode)k;
    }
    int max=m->max_keypermod;
    for(int i=0;i<8*max;i++) for(int j=0;j<nalt;j++) if(m->modifiermap[i]==alts[j]) m->modifiermap[i]=0;
    int base=Mod3MapIndex*max; int freei=-1;
    for(int j=0;j<nalt;j++) {
        freei=-1;
        for(int i=0;i<max;i++) if(!m->modifiermap[base+i]) { freei=base+i; break; }
        if(freei<0) { XFreeModifiermap(m); return 0; }
        m->modifiermap[freei]=alts[j];
    }
    int s=XSetModifierMapping(d,m); XFreeModifiermap(m); XSync(d,False);
    fprintf(stderr,"DRIVER_MAP Alt_keycodes=%d moved_to=Mod3 result=%d\\n",nalt,s); fflush(stderr);
    return s==MappingSuccess;
}
static void xsend_release(Display *d) {
    Window w=None; int revert; XGetInputFocus(d,&w,&revert);
    XEvent e; memset(&e,0,sizeof(e)); e.xkey.type=KeyRelease; e.xkey.display=d; e.xkey.window=w;
    e.xkey.root=DefaultRootWindow(d); e.xkey.time=CurrentTime; e.xkey.keycode=code(d,'L');
    e.xkey.state=ControlMask; e.xkey.same_screen=True;
    XSendEvent(d,w,False,KeyReleaseMask,&e); XSync(d,False);
    fprintf(stderr,"DRIVER_XSEND release keycode=%u supplied_state=0x%x server_mods=0x%x focus=0x%lx\n",e.xkey.keycode,e.xkey.state,server_mods(d),w); fflush(stderr);
}
static void xsend_pair(Display *d) {
    Window w=None; int revert; XGetInputFocus(d,&w,&revert);
    KeyCode kc=code(d,'L');
    for(int typ=KeyPress;typ<=KeyRelease;typ++) {
        XEvent e; memset(&e,0,sizeof(e)); e.xkey.type=typ; e.xkey.display=d; e.xkey.window=w;
        e.xkey.root=DefaultRootWindow(d); e.xkey.time=CurrentTime; e.xkey.keycode=kc;
        e.xkey.state=typ==KeyRelease?ControlMask:0; e.xkey.same_screen=True;
        XSendEvent(d,w,False,typ==KeyPress?KeyPressMask:KeyReleaseMask,&e); XSync(d,False);
    }
    fprintf(stderr,"DRIVER_XSEND pair keycode=%u server_mods=0x%x focus=0x%lx\n",kc,server_mods(d),w); fflush(stderr);
}
static void xsend_held_release(Display *d) {
    KeyCode kc=code(d,'L'); inject(d,kc,1,100);
    Window w=None; int revert; XGetInputFocus(d,&w,&revert);
    XEvent e; memset(&e,0,sizeof(e)); e.xkey.type=KeyRelease; e.xkey.display=d; e.xkey.window=w;
    e.xkey.root=DefaultRootWindow(d); e.xkey.time=CurrentTime; e.xkey.keycode=kc;
    e.xkey.state=ControlMask; e.xkey.same_screen=True;
    XSendEvent(d,w,False,KeyReleaseMask,&e); XSync(d,False);
    fprintf(stderr,"DRIVER_XSEND held_release keycode=%u supplied_state=0x%x server_mods=0x%x focus=0x%lx\\n",kc,e.xkey.state,server_mods(d),w); fflush(stderr);
}
static void focus_missed_release(Display *d) {
    Window app=None; int revert; XGetInputFocus(d,&app,&revert);
    Window dummy=XCreateSimpleWindow(d,DefaultRootWindow(d),1,1,8,8,0,0,0); XMapWindow(d,dummy); XSync(d,False);
    KeyCode kc=code(d,'L'); inject(d,kc,1,100);
    XSetInputFocus(d,dummy,RevertToParent,CurrentTime); XSync(d,False);
    inject(d,kc,0,100);
    XSetInputFocus(d,app,RevertToParent,CurrentTime); XSync(d,False);
    KeyCode letter=code(d,'a'); inject(d,letter,1,10); inject(d,letter,0,0);
    fprintf(stderr,"DRIVER_FOCUS app=0x%lx dummy=0x%lx release_delivered_outside_focus=0x%x\\n",app,dummy,server_mods(d)); fflush(stderr);
}
int main(int argc,char **argv) {
    if(argc<2) return 2;
    Display *d=XOpenDisplay(NULL); if(!d) return 3;
    if(!strcmp(argv[1],"map-control")) { int r=map_control_l_only(d); XCloseDisplay(d); return r?0:4; }
    if(!strcmp(argv[1],"unmap-control")) { int r=unmap_control(d); XCloseDisplay(d); return r?0:4; }
    if(!strcmp(argv[1],"map-alt")) { int r=remap_alt_to_mod3(d); XCloseDisplay(d); return r?0:4; }
    if(!strcmp(argv[1],"send-release")) { xsend_release(d); XCloseDisplay(d); return 0; }
    if(!strcmp(argv[1],"send-pair")) { xsend_pair(d); XCloseDisplay(d); return 0; }
    if(!strcmp(argv[1],"send-held-release")) { xsend_held_release(d); XCloseDisplay(d); return 0; }
    if(!strcmp(argv[1],"focus-missed")) { focus_missed_release(d); XCloseDisplay(d); return 0; }
    if(!strcmp(argv[1],"sequence")) {
        int delay=argc>2?atoi(argv[2]):100; const char *seq=argc>3?argv[3]:"L+ R+ L- R-";
        char *copy=strdup(seq), *save=NULL;
        for(char *tok=strtok_r(copy," ",&save);tok;tok=strtok_r(NULL," ",&save)) {
            char k=tok[0]; int down=tok[1]=='+'; inject(d,code(d,k),down,delay);
        }
        free(copy); XCloseDisplay(d); return 0;
    }
    XCloseDisplay(d); return 2;
}
