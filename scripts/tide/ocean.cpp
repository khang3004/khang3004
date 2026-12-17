// Orthographic, additive volume renderer for the profile's moon jelly.
// All motion is periodic in t. Project each bell sample and filament in 3D.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
using namespace std;
constexpr double pi = 3.141592653589793, tau = 2 * pi;
struct C {
    float r, g, b;
    C operator+(C v) const { return {r + v.r, g + v.g, b + v.b}; }
    C operator*(double k) const { return {float(k * r), float(k * g), float(k * b)}; }
    void operator+=(C v) { *this = *this + v; }
};
const C ice{.39, .92, 1.45}, rose{1.5, .32, .49}, pearl{1.3, 1.05, .79}, lilac{.64, .31, 1.18},
    blue{.12, .28, 1.14};
double sat(double x) { return clamp(x, 0., 1.); }
double sq(double x) { return x * x; }
double gauss(double x) { return exp(-x * x); }
double rnd(unsigned i) {
    i ^= i >> 16;
    i *= 0x7feb352d;
    i ^= i >> 15;
    i *= 0x846ca68b;
    i ^= i >> 16;
    return i / 4294967296.;
}
double noise(double x, double y) {
    int i = floor(x), j = floor(y);
    x -= i;
    y -= j;
    x = x * x * (3 - 2 * x);
    y = y * y * (3 - 2 * y);
    unsigned k = i + j * 3217;
    return ((1 - x) * rnd(k) + x * rnd(k + 1)) * (1 - y) +
           ((1 - x) * rnd(k + 3217) + x * rnd(k + 3218)) * y;
}
double fbm(double x, double y, int n = 7) {
    double a = .55, s = 0;
    for (int i = 0; i < n; i++) {
        s += a * (noise(x, y) - .5);
        x = x * 2.13 + 34;
        y = y * 2.07 + 32;
        a *= .55;
    }
    return s;
}
struct Scene {
    int w, h, water;
    double t, cx, cy, size, roll, pitch;
    bool phone;
    vector<C> b;
    Scene(int W, int H, double phase) : w(W), h(H), t(phase), phone(w < h), b(w * h) {
        water = h * (phone ? .868 : .796);
        cx = w * (phone ? .693 : .745) + .018 * w * sin(t);
        cy = h * (phone ? .594 : .397) + h * (.026 * sin(2 * t + .7) + .018 * cos(t));
        size = w * (phone ? .221 : .143);
        roll = .34 + .15 * cos(t - .6) + .04 * sin(2 * t);
        pitch = .23 + .13 * sin(t + .1);
    }
    void dot(double x, double y, C col) {
        if (x < 0 || y < 0 || x >= w - 1 || y >= h - 1)
            return;
        int a = int(x), k = int(y) * w + a;
        x -= a;
        y -= int(y);
        b[k] += col * ((1 - x) * (1 - y));
        b[k + 1] += col * (x * (1 - y));
        b[k + w] += col * ((1 - x) * y);
        b[k + w + 1] += col * (x * y);
    }
    void point(double x, double y, double z, C c) {
        double v = cos(pitch) * y + sin(pitch) * z;
        dot(cx + size * (x * cos(roll) - v * sin(roll)),
            cy + size * (x * sin(roll) + v * cos(roll)), c);
    }
    void sky() {
        for (int i = 0; i < w; i++) {
            double x = double(i) / w;
            double ridge[4];
            for (int n = 0; n < 4; n++) {
                double k = fbm(5 * x + 27 * n, 2.51, 9);
                ridge[n] = water - h * (.042 + .18 * sq(2 * x - 1) + .12 * k) * (.99 - .16 * n);
            }
            for (int j = 0; j < water; j++) {
                double y = double(j) / water;
                double cloud = fbm(x * 4 + 2, y * 7 + x * 3.2);
                double thin = fbm(x * 9, 30 * y + 6 * x + cloud * 4);
                double a = x - .71;
                double haze = gauss(a * 2.25) * gauss((1 - y) * 3.1);
                double v = gauss((x - .76) * 2.8) * gauss((y - .57) * 1.88);
                C col = C{.014, .017, .062} + C{.035, .072, .28} * (v * (1.05 + cloud * 1.6)) +
                        C{.28, .09, .46} * (v * y * (1. + cloud + thin * .6)) +
                        C{.87, .26, .24} * (haze * (.77 + cloud * .82 + thin * .67)) +
                        C{1.4, .86, .49} * (gauss((x - .57) * 3.8) * gauss((1 - y) * 9));
                col += C{.12, .18, .4} *
                       (gauss((y - .66 + x * .38 + cloud * .19) * 7) * sat((thin + .083) * 3) * x);
                col += rose * (gauss((y - .89 + cloud * .16) * 10) * sat((thin + .16) * 2) * .22);
                for (int n = 0; n < 4; n++)
                    if (j > ridge[n]) {
                        double light = .82 * gauss((x - .55) * 3.7) + .23;
                        col = (C{.52, .205, .49} * light + C{.054, .049, .15}) * (1.04 - n * .285) +
                              rose * (.15 * gauss((water - j) * 30. / h) * light);
                    }
                b[j * w + i] = col * (phone ? .96 : (.24 + .76 * sat((x - .24) * 2.5)));
            }
        }
    }
    void glint(double x, double y, double r, C c) {
        int m = ceil(6 * r);
        for (int a = -m; a <= m; a++)
            for (int q = -m; q <= m; q++) {
                double u = a / r, v = q / r;
                double k = 1.9 * gauss(u) * gauss(v) + .25 * gauss(u * .4) * gauss(v * .4) +
                           .89 * (gauss(u * .32) * gauss(v * 4) + gauss(v * .32) * gauss(u * 4));
                dot(x + a, y + q, c * k);
            }
    }
    void stars() {
        for (int i = 0; i < 1250; i++) {
            double x = rnd(i * 11) * w, y = rnd(11 * i + 2) * water;
            double l = .55 + .45 * cos(2 * t + 12 * rnd(i + 233));
            double k = pow(rnd(11 * i + 3), 5) * (.25 + l) * (.25 + .75 * x / w);
            if (i < 65) {
                x += cos(t + 9 * i) * 12;
                y += sin(t + 7 * i) * 17;
            }
            C c = (i % 3 ? ice : pearl) * k;
            if (i % 25 == 0)
                glint(x, y, .75 + 1.1 * rnd(i + 37), c);
            else
                dot(x, y, c);
        }
        for (int i = 0; i < 3; i++) {
            double u = t / tau + i / 3.;
            u -= floor(u);
            double sx = (.5 + .53 * rnd(141 + i) - .31 * u) * w,
                   sy = (.05 + .24 * rnd(i + 112) + .21 * u) * h;
            for (int j = 0; j < 180; j++)
                dot(sx + .45 * j, sy - .15 * j, pearl * (sq(sin(pi * u)) * .35 * exp(-j * .025)));
        }
    }
    void arms() {
        // Thin drifting tentacles, then the thicker ruffled oral arms.
        for (int a = 0; a < 108; a++) {
            double p = a * 2.39996, L = (.78 + 1.48 * rnd(57 * a + 7)) * (phone ? .85 : 1.);
            double radius = .21 + .69 * rnd(a + 14), phase = rnd(a + 8) * tau;
            bool ribbon = a < 11;
            if (ribbon) {
                radius = .24;
                L = (1.25 + .67 * rnd(a + 14)) * (phone ? .82 : 1.);
            }
            double step = .63 / size;
            for (double s = 0; s < L; s += step) {
                double u = s / L, m = 1 - exp(-s * 3);
                double rad = radius * (1 - .72 * m) + .055 * cos(4 * s + 2 * t);
                double x = rad * cos(p) +
                           m * (.095 * sin(7 * s + phase - 2 * t) + .13 * cos(3 * s - t + phase) +
                                .025 * sin(19 * s + p - 2 * t) - .29 * s + .16 * sin(s * 5 - t));
                double z = rad * sin(p) + m * .15 * cos(s * 8 - 2 * t + phase);
                double y = -.19 + s + .055 * sin(2 * t - s * 3 + p);
                double f = pow(1 - u, .8) * (.55 + .45 * sin(s * 12 - 3 * t + p)) + .07;
                C c = (a % 4 == 0 ? ice : a % 4 == 1 ? rose : a % 4 == 2 ? lilac : pearl);
                double sparkle = gauss((sin(7 * s - 2 * t + phase)) * 10);
                if (!ribbon) {
                    point(x, y, z,
                          c * ((.12 + .94 * pow(rnd(a + 123), 4)) * f + .45 * sparkle * (1 - u)));
                    if (a % 5 == 0)
                        point(x + .004, y, z, c * (.24 * f));
                } else {
                    double q = 19 * s + phase - 3 * t,
                           width = (.09 + .044 * sin(30 * s + 1.6 * phase - 5 * t)) * (1 - .84 * u);
                    for (int j = -15; j <= 15; j++) {
                        double v = j / 15., d = width * v;
                        double ripple = .04 * v * sin(54 * s + 3 * v + phase - 2 * t) +
                                        .013 * sin(93 * s + 3 * v + p - 3 * t);
                        point(x + cos(.38 * (19 * s + phase) - t) * d + ripple,
                              y + .047 * cos(q) * v, z + sin(q) * d,
                              (c + rose * .32) *
                                  ((.035 + .24 * pow(abs(v), 12)) * (f + .15) * (1 - u)));
                    }
                }
            }
        }
    }
    void jelly() {
        double pulse = sin(2 * t + .82);
        int N = int(tau * size * 1.45), M = int(size * 2.35);
        for (int i = 0; i < N; i++) {
            double a = i * tau / N, dx = cos(a), dz = sin(a), front = .62 + .38 * dz;
            double edge = .093 * sin(12 * a + 1.3 * sin(3 * a) + 2 * t) + .04 * cos(36 * a - t) +
                          .009 * cos(84 * a + t);
            for (int j = 1; j < M; j++) {
                double v = double(j) / M, theta = v * 1.81;
                double r =
                    sin(theta) * (1 + .084 * pulse + .034 * sin(a * 4 - t) + edge * v * v * .28);
                double x = dx * r, z = dz * r,
                       y = -.13 - (.825 - .112 * pulse) * cos(theta) + edge * pow(v, 5);
                double f = abs(cos(theta) * cos(pitch) + dz * sin(theta) * sin(pitch));
                double rim = gauss(14 * f) + .28 * gauss(5 * f);
                double phi =
                    a + .026 * sin(9 * v - 2 * t + sin(6 * a)) + .03 * sin(5 * a + 3 * v + t);
                double rib = pow(.5 + .5 * cos(27 * phi), 19),
                       vein = pow(.5 + .5 * cos(104 * phi + 4 * v), 8);
                double grain = rnd(i * 617 + j), dust = pow(grain, 65);
                double stripe = gauss((v - .96) * 98) + .48 * gauss((v - .9) * 113) +
                                .2 * gauss((v - .8) * 165);
                double pink = sat(.5 + .75 * dx + .34 * sin(a * 3 + v * 3.8 - t));
                C col = ice * (1 - pink) + rose * pink;
                double g = .022 + .078 * rim + .022 * vein + .13 * rib + .35 * stripe +
                           .036 * gauss((v - .94) * 15);
                C light = col * g + blue * (.039 + .028 * cos(a * 18 + 2 * v)) +
                          (pearl + col) * ((.68 * dust + .014 * grain) * (.34 + v)) +
                          pearl * (.16 * gauss((v - .49) * 11) * gauss((dx - .58) * 5));
                point(x, y, z, light * (front * sin(theta) * (.86 + .24 * pulse)));
                if (j % 3 == 0 && i % 2 == 0)
                    point(x * .76, y * .83 + .065, z * .76,
                          (rose + pearl * .4) * (sin(theta) * (.35 + rib) *
                                                 (.33 + .26 * sin(5 * a + v * 3 + 2 * t))));
            }
        }
        for (int a = 0; a < 19; a++) {
            double p = a * tau / 19 + .22 * sin(t + a * 9);
            for (int i = 0; i < 330; i++) {
                double v = i / 330., r = (.09 + .77 * v) * (.8 + .1 * pulse);
                point(r * cos(p + v * .7), -.57 + .57 * v + .035 * sin(v * 25 - 2 * t + a),
                      r * sin(p + v * .7), pearl * (.23 + .18 * cos(v * 21 + t * 2)));
            }
        }
        for (int i = 0; i < 420; i++) {
            double x = cx + size * ((rnd(i + 1) - .58) * 3 + .12 * sin(t + i));
            double y = cy + size * ((rnd(i + 323) - .38) * 3 + .21 * cos(t + i * 2));
            if (y < water)
                glint(x, y, .42 + .99 * rnd(i + 33),
                      (i % 3 == 0 ? ice : pearl) * (.6 + .59 * sin(i + 2 * t)) * sq(rnd(i + 16)));
        }
    }
    void reflect() {
        for (int j = water; j < h; j++)
            for (int i = 0; i < w; i++) {
                double v = (j - water) / double(h - water), u = i / double(w), d = .02 + v;
                double s = fbm(6 * u, 42 * sqrt(d) + .6 * sin(t + v * 18), 4);
                double n = noise(i * .028 + 2 * sin(t), j * 1.6 + .6 * cos(t + v * 17)) - .5;
                int y = clamp(int(water - 1 - ((v * .9) + .36 * d * s + .13 * n) * h * .5), 0,
                              water - 1);
                int x = clamp(int(i + (n + s) * d * w * .08), 0, w - 1);
                C refl = b[y * w + x];
                double path = gauss((u - .59) / (.062 + .07 * v));
                C glimmer = pearl * (path * max(0., s + n - .19) * 2.0);
                b[j * w + i] =
                    refl * ((.57 + .42 * n) * (1 - .64 * v)) + glimmer + blue * (.046 + .05 * v);
            }
    }
};
extern "C" void frame(int w, int h, float *out, const float *backdrop, double phase) {
    Scene scene(w, h, phase);
    if (!backdrop)
        scene.sky();
    else {
        copy_n((const C *)backdrop, w * h, scene.b.begin());
        scene.stars();
        scene.arms();
        scene.jelly();
        scene.reflect();
    }
    copy(scene.b.begin(), scene.b.end(), (C *)out);
}
