// Copyright (C) 2026 Trinity Desktop Project
// Distributed under the terms of the GNU General Public License version 2 or later.
#include <tqapplication.h>
#include <tqwidget.h>
#include <tqevent.h>
#include <tqpaintdevice.h>
#include <X11/Xlib.h>
#include <X11/XKBlib.h>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

class KeyWidget : public TQWidget {
public:
    KeyWidget(int target, const char *blockFile) : target_(target), seen_(0), blockFile_(blockFile) {
        setFocusPolicy(StrongFocus);
        resize(320, 180);
        if (blockFile_) startTimer(800);
    }
    void keyPressEvent(TQKeyEvent *e) { record("press", e); }
    void keyReleaseEvent(TQKeyEvent *e) { record("release", e); }
    void timerEvent(TQTimerEvent *e) {
        killTimer(e->timerId());
        if (blockFile_) {
            FILE *f = fopen(blockFile_, "w");
            if (f) { fputs("blocking\n", f); fclose(f); }
            Display *d = TQPaintDevice::x11AppDisplay();
            XSync(d, False);
            usleep(3000000);
            XkbStateRec st;
            int mods = XkbGetState(d, XkbUseCoreKbd, &st) == Success ? st.mods : -1;
            fprintf(stderr, "APP_UNBLOCK current_server_mods=0x%x\n", mods);
            fflush(stderr);
        }
    }
private:
    void record(const char *kind, TQKeyEvent *e) {
        fprintf(stderr, "APP_EVENT %s key=%d state=0x%x after=0x%x auto=%d\n",
                kind, e->key(), e->state(), e->stateAfter(), e->isAutoRepeat());
        fflush(stderr);
        if (target_ > 0 && ++seen_ >= target_) tqApp->quit();
    }
    int target_, seen_;
    const char *blockFile_;
};

int main(int argc, char **argv) {
    int target = argc > 1 ? atoi(argv[1]) : 4;
    const char *blockFile = getenv("TQT_TEST_BLOCK_FILE");
    TQApplication app(argc, argv);
    KeyWidget w(target, blockFile);
    w.show();
    w.setFocus();
    app.processEvents();
    Display *d = TQPaintDevice::x11AppDisplay();
    XSetInputFocus(d, w.winId(), RevertToParent, CurrentTime);
    XSync(d, False);
    if (getenv("TQT_TEST_READY_FILE")) {
        FILE *f = fopen(getenv("TQT_TEST_READY_FILE"), "w");
        if (f) { fputs("ready\n", f); fclose(f); }
    }
    return app.exec();
}
