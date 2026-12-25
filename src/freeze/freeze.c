/* freeze — cover the whole X screen with a still copy of it until killed.
 * Prints "ready" once the frozen frame is on screen. Used by `shot region`. */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t quit;
static void bye(int s) { (void)s; quit = 1; }

int main(void) {
	Display *dpy = XOpenDisplay(NULL);
	if (!dpy) return 2;
	int scr = DefaultScreen(dpy);
	Window root = RootWindow(dpy, scr);
	int w = DisplayWidth(dpy, scr), h = DisplayHeight(dpy, scr);

	Pixmap pm = XCreatePixmap(dpy, root, w, h, DefaultDepth(dpy, scr));
	XGCValues gv = { .subwindow_mode = IncludeInferiors };
	GC gc = XCreateGC(dpy, root, GCSubwindowMode, &gv);
	XCopyArea(dpy, root, pm, gc, 0, 0, w, h, 0, 0);

	XSetWindowAttributes wa = { .override_redirect = True, .background_pixmap = pm };
	Window win = XCreateWindow(dpy, root, 0, 0, w, h, 0, CopyFromParent, InputOutput,
	                           CopyFromParent, CWOverrideRedirect | CWBackPixmap, &wa);
	XStoreName(dpy, win, "freeze");
	XClassHint ch = { "freeze", "freeze" };
	XSetClassHint(dpy, win, &ch);
	XSelectInput(dpy, win, ExposureMask);
	XMapRaised(dpy, win);

	XEvent ev;
	do XNextEvent(dpy, &ev); while (ev.type != Expose);
	XSync(dpy, False);
	usleep(30000); /* one compositor frame */
	printf("ready\n");
	fflush(stdout);

	signal(SIGTERM, bye); signal(SIGINT, bye); signal(SIGHUP, bye);
	while (!quit) pause();
	XDestroyWindow(dpy, win);
	XCloseDisplay(dpy);
	return 0;
}
