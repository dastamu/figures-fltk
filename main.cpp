// main.cpp
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Widget.H>
#include <FL/fl_draw.H>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>

class Canvas : public Fl_Widget {
    static constexpr int    SHAPE_COUNT = 12;
    static constexpr double PI = 3.14159265358979323846;

    static constexpr const char* NAMES[SHAPE_COUNT] = {
        //"Koło", "Kwadrat", "Trójkąt", "Pięciokąt", "Sześciokąt"
        "Triangle (3)","Square (4)","Pentagon (5)","Hexagon (6)","Heptagon (7)",
        "Octagon (8)","Nonagon (9)","Decagon (10)","11-gon (11)","12-gon (12)",
        "13-gon (13)",
        "Circle (infinity)" //∞
    };

    int shape = 0;
    int cnt = 0;
    Fl_Color color = FL_RED;

    static void timer_cb(void* data) {
        Canvas* c = static_cast<Canvas*>(data);
        c->next_shape();
        Fl::repeat_timeout(1.0, timer_cb, data);
    }

    void next_shape() {
        shape = (shape + 1) % SHAPE_COUNT;
        color = fl_rgb_color(rand() % 256, rand() % 256, rand() % 256);
        redraw();
    }

    static void draw_regular_polygon(int n, double cx, double cy, double r) {
        fl_begin_polygon();
        for (int i = 0; i < n; ++i) {
            double a = -PI / 2.0 + 2.0 * PI * i / n;
            fl_vertex(cx + r * std::cos(a), cy + r * std::sin(a));
        }
        fl_end_polygon();
    }

public:
    Canvas(int X, int Y, int W, int H) : Fl_Widget(X, Y, W, H) {
        color = fl_rgb_color(rand() % 256, rand() % 256, rand() % 256);
        Fl::add_timeout(1.0, timer_cb, this);
    }

protected:
    void draw() override {
        auto t0 = std::chrono::steady_clock::now();   // start time stamp

        //fl_color(FL_BLACK);
        fl_color(fl_rgb_color(30, 36, 30));
        fl_rectf(x(), y(), w(), h());

        int cx = x() + w() / 2;
        int cy = y() + h() / 2;
        int r  = (w() < h() ? w() : h()) / 2.5;

        // --- draw figure ---
        fl_color(color);
        switch (shape) {
        default: fl_pie(cx - r, cy - r, 2 * r, 2 * r, 0, 360); break;
        case 0: draw_regular_polygon(3, cx, cy, r);            break;
        //case 1: fl_rectf(cx - r, cy - r, 2 * r, 2 * r);        break;
        case 1: draw_regular_polygon(4, cx, cy, r);            break;
        case 2: draw_regular_polygon(5, cx, cy, r);            break;
        case 3: draw_regular_polygon(6, cx, cy, r);            break;
        case 4: draw_regular_polygon(7, cx, cy, r);            break;
        case 5: draw_regular_polygon(8, cx, cy, r);            break;
        case 6: draw_regular_polygon(9, cx, cy, r);            break;
        case 7: draw_regular_polygon(10, cx, cy, r);           break;
        case 8: draw_regular_polygon(11, cx, cy, r);           break;
        case 9: draw_regular_polygon(12, cx, cy, r);           break;
        case 10: draw_regular_polygon(13, cx, cy, r);           break;
        }

        // --- draw signature under the figure ---
        fl_color(FL_GRAY);
        fl_font(FL_HELVETICA_BOLD, 20);
        fl_draw(NAMES[shape], x(), cy + r + 10, w(), 30, FL_ALIGN_CENTER);

        auto t1 = std::chrono::steady_clock::now();   // stop time stamp
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

        // --- draw time ---
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%.3f ms", ms);
        fl_color(FL_DARK_GREEN);
        fl_font(FL_COURIER, 16);
        fl_draw(buf, x() + 5, y() + 5, w() - 10, 20, FL_ALIGN_RIGHT | FL_ALIGN_TOP | FL_ALIGN_INSIDE);

        // --- counter ---
        cnt++;
        std::snprintf(buf, sizeof(buf), "%d psc.", cnt);
        fl_color(FL_DARK_GREEN);
        fl_font(FL_COURIER, 16);
        fl_draw(buf, x() + 5, y() + 5, 10, 20, FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_INSIDE);
    }
};

constexpr const char* Canvas::NAMES[];

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    Fl_Double_Window win(400, 420, "FLTK - figures every 1 s");
    Canvas canvas(0, 0, 400, 420);
    win.resizable(canvas);
    win.end();
    win.show();

    return Fl::run();
}
