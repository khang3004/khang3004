// Periodic 3D light sculptures above a mountain lake.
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
struct V {
    double x, y, z;
    V operator+(V v) const { return {x + v.x, y + v.y, z + v.z}; }
    V operator-(V v) const { return {x - v.x, y - v.y, z - v.z}; }
    V operator*(double k) const { return {x * k, y * k, z * k}; }
};
struct Scene {
    int w, h, water;
    double t, cx, cy, size, alpha;
    bool phone;
    vector<C> b;
    Scene(int W, int H, double phase) : w(W), h(H), t(phase), phone(w < h), b(w * h) {
        water = h * (phone ? .868 : .796);
        cx = w * (phone ? .709 : .746);
        cy = h * (phone ? .61 : .39);
        size = w * (phone ? .206 : .154);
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
    // Project model coordinates onto the sky. Depth controls the apparent size.
    V project(V p) const {
        double k = size / (1. - p.z * .115);
        return {cx + k * p.x, cy - k * p.y, p.z};
    }
    void light(V p, C c, double r = 0) {
        V q = project(p);
        double margin =
            phone ? sat(max((q.x - 344) / 26., (q.y - 583) / 24.)) : sat((q.x - 586) / 110.);
        c = c * (alpha * margin * sat((water - q.y) / 38.));
        if (r > 0)
            glint(q.x, q.y, r, c);
        else
            dot(q.x, q.y, c);
    }
    void line(V a, V b, C c) {
        V delta = project(b) - project(a);
        int n = 1 + int(hypot(delta.x, delta.y) * 1.55);
        for (int i = 0; i < n; i++)
            light(a + (b - a) * (double(i) / n), c * .64);
    }
    static C gradient(double x) {
        double u = sat(.5 + .6 * x);
        return ice * (1 - u) + rose * u + lilac * (.53 * 4 * u * (1 - u));
    }

    void vision(double phase) {
        // A swept-wing jet in a shallow bank, viewed from above.
        double bank = .72 + .30 * sin(phase * 4 + .5), angle = .57 + .16 * sin(phase * 4);
        auto plane = [&](double x, double y, double z) {
            double v = sin(bank) * y - cos(bank) * z;
            return V{x * cos(angle) - v * sin(angle), x * sin(angle) + v * cos(angle),
                     cos(bank) * y + sin(bank) * z};
        };
        double scan = 1.45 * sin(phase * 4.6);
        auto shader = [&](double x, double z, double power) {
            return (gradient(z + .26 * x) * power + pearl * (.28 * gauss(14 * (x - scan))));
        };
        // Fuselage and turbofan nacelles.
        for (int e = -1; e <= 1; e++) {
            bool engine = e != 0;
            double z = e * .438, y = engine ? -.103 : 0.;
            auto hull = [&](double u, double a) {
                double x = engine ? .11 + .15 * u : 1.24 * u;
                double r = engine ? .078 * (.95 + .05 * u)
                                  : .13 * sqrt(sat((1 - u) * 3.4)) * sqrt(sat(1.24 + 1.12 * u));
                return plane(x, y + (engine ? 0. : .035 * sq(u)) + r * sin(a), z + r * cos(a));
            };
            int n = engine ? 76 : 624;
            for (int i = 0; i < n; i++) {
                double u = 2. * i / n - 1;
                for (int j = 0; j < 128; j++) {
                    double l =
                        .036 + .24 * (j % 8 == 0) + .18 * (i % 12 == 0) + .38 * (j == 8 || j == 52);
                    if (engine)
                        l *= .59;
                    if (!engine && u > .74 && u < .848 && j > 12 && j < 57)
                        l *= .12;
                    light(hull(u, j * tau / 128), shader(engine ? .11 + .15 * u : 1.24 * u,
                                                         z + cos(j * tau / 128) * .24, l));
                }
            }
            if (engine) {
                for (int i = 0; i < 180; i++) {
                    double a = tau * i / 180;
                    light(hull(1, a), pearl * .6);
                    light(hull(-1, a), ice * .55);
                }
            } else {
                for (int j : {10, 54})
                    for (int i = 0; i < 26; i++)
                        light(hull(-.52 + i * .045, j * tau / 128), pearl * 1.18, 1.13);
            }
        }
        for (int sign : {-1, 1}) {
            for (int tail : {0, 1}) {
                int span = tail ? 105 : 338;
                for (int i = 0; i < span; i++) {
                    double u = double(i) / span;
                    double z = sign * (tail ? .455 : 1.22) * u;
                    double y = tail ? .085 : .095 * u + .075 * pow(u, 32);
                    for (int j = 0; j < 132; j++) {
                        double v = j / 132.;
                        double x = tail ? -.748 - .356 * u - (.29 - .187 * u) * v
                                        : .335 - .789 * u - (.651 - .542 * u) * v;
                        double l = .047 + .25 * (j % 12 == 0) + .15 * (i % 15 == 0) +
                                   .7 * (j < 2 || j >= 130 || i >= span - 2);
                        double f = gauss(14 * (x - scan));
                        light(plane(x, y + .026 * sin(v * pi), z),
                              shader(x, z, l * (tail ? .37 : .83)) + rose * (.12 * f) +
                                  pearl * (.34 * pow(rnd(i * 132 + j), 30)));
                    }
                }
            }
            light(plane(-.47, .17, sign * 1.22), sign == 1 ? rose : ice, 3.6);
            // Luminous wake from the engines.
            for (int j = 0; j < 35; j++) {
                double a = tau * rnd(j + 2), radius = .061 * rnd(j + 77);
                for (int i = 0; i < 590; i++) {
                    double u = i / 590., r = radius + .18 * u;
                    double p = a + u * 6 - phase * 12;
                    V v = plane(-.04 - 1.92 * u, -.06 + r * sin(p), sign * .438 + r * cos(p));
                    v.y += .56 * u * u;
                    v.x -= .25 * u * u;
                    light(v, gradient(sign * .7 + u * .4) *
                                 ((.115 + .43 * pow(rnd(j + 44), 4)) * sq(1 - u) *
                                  (.68 + .32 * cos(17 * u - 24 * phase + j))));
                }
            }
        }
        for (int i = 0; i < 135; i++)
            for (int j = 0; j < 68; j++) {
                double u = i / 135., v = j / 68.;
                light(plane(-.68 - .43 * u - v * (.49 - .36 * u), .04 + .42 * u, 0),
                      ice * (.075 + .3 * (i % 14 == 0 || j % 12 == 0) +
                             .51 * (j == 0 || j == 67 || i == 134)));
            }
        light(plane(1.232, .035, 0), pearl, 3.3);
        // Image patches sweep over the silhouette in screen space.
        for (int i = -7; i <= 7; i++)
            for (int j = -5; j <= 5; j++) {
                double x = i * .15, y = j * .15, u = x * cos(angle) + y * sin(angle),
                       v = y * cos(angle) - x * sin(angle);
                double d =
                    max(abs(v) - .83, min(abs(v) - .16, abs(u + .51 * abs(v)) - .35 + .2 * abs(v)));
                double f = gauss((u - scan) * 4.4) * sat(1 - 4 * d);
                if (f < .02)
                    continue;
                for (int a = -12; a <= 12; a++)
                    for (int b = -12; b <= 12; b++)
                        light({x + .0056 * a, y + .0056 * b, 0},
                              pearl * (f * (abs(a) == 12 || abs(b) == 12 ? .43 : .086)));
            }
    }
    V token(int i) const {
        if (phone)
            return V{-1.015 + .87 * (i - 2), -.95 + .034 * sq(i - 2), 0};
        return V{.49 * (i - 2), -.48 + .08 * sq((i - 2) * .66), .025 * (i - 2)};
    }
    void attention(double phase) {
        // Each head follows a separate curved ribbon from the query to the keys.
        int focus = phone ? 3 : 1;
        double width = phone ? .383 : .217, halfHeight = phone ? .164 : .115;
        for (int i = 0; i < 5; i++) {
            V center = token(i);
            C color = i == focus ? pearl : gradient(i * .48 - 1.);
            for (int layer = 0; layer < 5; layer++) {
                V c = center + V{0., -.041 * layer, -(phone ? .041 : .076) * layer};
                double gain = 1. - layer * .16;
                for (int k = 0; k < 4; k++) {
                    V a = {k % 3 == 0 ? -width : width, k < 2 ? halfHeight : -halfHeight, 0};
                    int m = (k + 1) % 4;
                    V b = {m % 3 == 0 ? -width : width, m < 2 ? halfHeight : -halfHeight, 0};
                    if (layer == 0 || k == 2)
                        line(c + a, c + b, color * (gain * .95));
                    if (layer > 0 && (k == 0 || k == 2)) {
                        V edge = {k == 0 ? -width : width, -halfHeight, 0.};
                        line(c + edge, center + edge, color * .24);
                    }
                }
            }
            V face = project(center);
            double scale = size / (1 - .115 * center.z);
            for (int x = max(0, int(face.x - width * scale) + 1);
                 x < min(double(w), face.x + width * scale); x++)
                for (int y = max(0, int(face.y - halfHeight * scale) + 1);
                     y < min(double(h), face.y + halfHeight * scale); y++) {
                    C &pixel = b[y * w + x];
                    pixel = pixel * (1 - .83 * alpha) + color * (.069 * alpha);
                }
            light(center + V{0, halfHeight, 0}, color * 1.6, 3.4);
            if (i == focus)
                continue;
            V start = token(focus) + V{0, halfHeight, 0}, end = center + V{0, halfHeight, 0};
            for (int j = 0; j < 86; j++) {
                double a = tau * rnd(j + 49), r = sqrt(rnd(j + 354)), head = (j % 3 - 1) * .36;
                auto fiber = [&](double u) {
                    double depth = head + r * .19 * sin(a + 7 * u + 4 * phase);
                    double height = .56 + .208 * abs(i - focus) +
                                    .124 * r * cos(a + 7 * u + 5 * phase) + head * .31;
                    double bend = .75 * sin(phase * 4 + depth + .3);
                    V v = start * (1 - u) + end * u;
                    if (phone) {
                        // Lead the long arcs over the subtitle before descending to the left.
                        double q = i < focus ? pow(u, 5.25) : u;
                        v.x = start.x * (1 - q) + end.x * q + .13 * sin(tau * u);
                        height *= 1.42;
                    } else
                        v.x += .1 * sin(tau * u) * (i < focus ? 1 : -1);
                    v.y += height * sin(pi * (phone && i == 0 ? pow(u, .69) : u));
                    v.z += depth * sin(pi * u);
                    return V{v.x + sin(bend) * v.z, v.y - .14 * v.z, v.z * cos(bend)};
                };
                double pulse = phase * 1.25 + .5 + .139 * i + .24 * head;
                for (int k = 0; k < 705; k++) {
                    double u = k / 705.;
                    double l = .024 + .16 * pow(rnd(j * 99 + 3), 4);
                    double sparkle = pow(rnd(k + j * 707), 35);
                    light(fiber(u), (color * .76 + gradient(head * 2) * .45) * (l + .34 * sparkle) +
                                        pearl * (.205 * gauss(27 * remainder(u - pulse, 1.))));
                }
                if (j % 17 == 1)
                    light(fiber(pulse - floor(pulse)), pearl, 1.73);
            }
        }
    }

    void reward(double phase) {
        double yaw = .53 + .38 * sin(phase * 4);
        auto height = [](double x, double z) {
            return 1.015 * gauss((x - .32) * 2.43) * gauss((z + .32) * 2.32) +
                   .57 * gauss((x + .55) * 3.2) * gauss((z + .29) * 3.1) +
                   .38 * gauss((x + .24) * 2.9) * gauss((z - .57) * 4.2) +
                   .051 * sin(5 * x - 3 * z);
        };
        auto surface = [&](double x, double z) {
            double a = x * cos(yaw) - z * sin(yaw), b = x * sin(yaw) + z * cos(yaw);
            return V{a * .91, height(x, z) - .315 - .43 * b, b * .75};
        };
        for (int i = 0; i <= 50; i++)
            for (int j = 0; j <= 655; j++)
                for (int k : {0, 1}) {
                    double x = i / 25. - 1, z = j / 327.5 - 1;
                    if (k)
                        swap(x, z);
                    double h = height(x, z);
                    C c = gradient(1.6 * h - x * .25 - .68);
                    double glow = gauss(22 * (h - .62 - .53 * sin(phase * 6)));
                    double power = .32 + .24 * h + .42 * (i % 5 == 0) + .81 * glow;
                    light(surface(x, z), c * (.55 * power) + pearl * (.18 * glow));
                }
        // A sequence of actions climbs to the high-reward state.
        auto path = [&](double u) {
            return surface(-.72 + 1.04 * u + .167 * sin(3 * tau * u) * sin(pi * u),
                           .84 - 1.16 * u + .107 * sin(2 * tau * u)) +
                   V{0, .032, 0};
        };
        double pos = sat(.65 + phase * 1.84);
        for (int i = 0; i <= 810; i++) {
            double u = i / 810.;
            V p = path(u);
            if (u <= pos || i % 20 < 8)
                light(p, (pearl + rose * .36) * (u <= pos ? 1.1 : .28));
            if (i % 54 == 0)
                light(p, pearl * (u <= pos ? 1.35 : .28), 2.3);
        }
        light(path(pos), pearl * 2., 4.7);
        V peak = path(1.);
        line(peak, peak + V{0, .145, 0}, pearl * .77);
        light(peak + V{0, .15, 0}, pearl * (1.36 + pos), 4.8);
    }

    void models() {
        double u = t * 3 / tau;
        // Blend neighbouring scenes through an orbit of expanding fragments.
        double burst = pow(sq(sin(pi * u)), 7);
        alpha = 1;
        for (int i = 0; i < 5300; i++) {
            double a = tau * rnd(i + 533) + t * 2;
            double r = .98 + .14 * sin(3 * a + t) + (.18 + .64 * burst) * (rnd(i + 86) - .5);
            double z = sin(a) * r;
            V p = {r * cos(a),
                   .49 * z + .28 * r * cos(a) + (.19 + burst * 1.21) * (rnd(61 * i + 7) - .5),
                   z * .8};
            double k = pow(rnd(i + 121), 7) * (.51 + .49 * sin(3 * t + 7 * i));
            light(p, gradient(p.x) * ((.24 + 2.45 * burst) * k + .039 + .18 * burst),
                  i % 61 == 0 ? 1.25 : 0);
        }
        for (int j = 0; j < 56; j++) {
            double a = t * 2 + tau * rnd(j + 5);
            for (int i = 0; i < 550; i++) {
                double q = i / 550.;
                double p = a + q * 2.8;
                double r = .6 + .46 * rnd(j + 22) + .18 * cos(p * 3 + t + j * .045);
                V pos = {r * cos(p),
                         r * sin(p) * .59 + .34 * r * cos(p) + .2 * sin(3 * p + j * .34),
                         r * sin(p) * .76};
                light(pos, gradient(pos.x) * ((.017 + .33 * burst) * sq(sin(q * pi))));
            }
        }
        for (int i = 0; i <= 3; i++) {
            double phase = u - i;
            if (abs(phase) >= .59)
                continue;
            double f = sat((.59 - abs(phase)) / .27);
            alpha = f * f * (3 - 2 * f);
            size *= .67 + .33 * alpha;
            if (i % 3 == 0)
                vision(phase);
            if (i == 1)
                attention(phase);
            if (i == 2)
                reward(phase);
            size /= .67 + .33 * alpha;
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
                double shade =
                    gauss((u - (phone ? .5 : .746)) / (phone ? .43 : .21)) * gauss((v - .51) / .24);
                b[j * w + i] = b[j * w + i] * (1 - .76 * shade);
            }
    }
};
// Keep the compositor's text aligned with the projected tile centres.
extern "C" void word_centers(int w, int h, double *out) {
    Scene scene(w, h, 0);
    for (int i = 0; i < 5; i++) {
        V p = scene.project(scene.token(i));
        out[2 * i] = p.x;
        out[2 * i + 1] = p.y;
    }
}
extern "C" void frame(int w, int h, float *out, const float *backdrop, double phase) {
    Scene scene(w, h, phase);
    if (!backdrop)
        scene.sky();
    else {
        copy_n((const C *)backdrop, w * h, scene.b.begin());
        scene.stars();
        scene.models();
        scene.reflect();
    }
    copy(scene.b.begin(), scene.b.end(), (C *)out);
}
