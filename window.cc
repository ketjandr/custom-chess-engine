#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <iostream>
#include <cstdlib>
#include <string>
#include <unistd.h>
#include "window.h"

using namespace std;

Xwindow::Xwindow(int width, int height) : width{width}, height{height} {
    d = XOpenDisplay(nullptr);
    if (!d) {
        cerr << "Cannot open display" << endl;
        exit(1);
    }
    s = DefaultScreen(d);
    w = XCreateSimpleWindow(d, RootWindow(d, s), 10, 10, width, height, 1,
                            BlackPixel(d, s), WhitePixel(d, s));
    XSelectInput(d, w, ExposureMask | KeyPressMask);
    XMapRaised(d, w);

    Pixmap pix = XCreatePixmap(d, w, width, height, DefaultDepth(d, s));
    gc = XCreateGC(d, pix, 0, (XGCValues *)0);

    XFlush(d);

    // Set up basic colors
    XColor xcolour;
    Colormap cmap = DefaultColormap(d, s);
    const char *color_names[5] = {"white", "black", "red", "green", "blue"};

    for (int i = 0; i < 5; ++i) {
        XParseColor(d, cmap, color_names[i], &xcolour);
        XAllocColor(d, cmap, &xcolour);
        colours[i] = xcolour.pixel;
    }

    XSetForeground(d, gc, colours[Black]);

    // Make window non-resizable
    XSizeHints hints;
    hints.flags = (USPosition | PSize | PMinSize | PMaxSize);
    hints.height = hints.base_height = hints.min_height = hints.max_height = height;
    hints.width = hints.base_width = hints.min_width = hints.max_width = width;
    XSetNormalHints(d, w, &hints);

    XSynchronize(d, True);
    usleep(1000);
}

Xwindow::~Xwindow() {
    XFreeGC(d, gc);
    XCloseDisplay(d);
}

int Xwindow::getWidth() const { return width; }
int Xwindow::getHeight() const { return height; }

void Xwindow::fillRectangle(int x, int y, int width, int height, unsigned long pixel) {
    XSetForeground(d, gc, pixel);
    XFillRectangle(d, w, gc, x, y, width, height);
    XSetForeground(d, gc, colours[Black]);  // restore default
}

void Xwindow::drawString(int x, int y, string msg) {
    XDrawString(d, w, DefaultGC(d, s), x, y, msg.c_str(), msg.length());
}

int Xwindow::getHexColour(const std::string &hexCode) {
    XColor xcolour;
    Colormap cmap = DefaultColormap(d, s);

    std::string full = "#" + hexCode;  // ensure format like "#DEB887"
    if (!XParseColor(d, cmap, full.c_str(), &xcolour) ||
        !XAllocColor(d, cmap, &xcolour)) {
        std::cerr << "Failed to allocate color: " << full << std::endl;
        return colours[Black];  // fallback
    }
    return xcolour.pixel;
}

void Xwindow::setColour(int colour) {
    XSetForeground(d, gc, colours[colour]);
}

void Xwindow::drawBigString(int x, int y, std::string msg) {
    XFontStruct *font = XLoadQueryFont(d, "-*-helvetica-bold-r-*-*-28-*-*-*-*-*-*-*");
    if (!font) {
        std::cerr << "Cannot load font!" << std::endl;
        return;
    }

    XSetFont(d, gc, font->fid);
    XDrawString(d, w, gc, x, y, msg.c_str(), msg.length());
    XUnloadFont(d, font->fid); // optional cleanup
}
