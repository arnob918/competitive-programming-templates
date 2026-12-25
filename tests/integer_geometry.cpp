// Segments are compared with an exact 128-bit check, up to 10^9.
// Hulls are checked for turning one way, and for containing every point.
#include "../geometry/integer_geometry.cpp"
#include "test.h"

int side(point p, point q, point r) {
    __int128 v = (__int128)(q.x - p.x) * (r.y - p.y) - (__int128)(q.y - p.y) * (r.x - p.x);
    return v > 0 ? 1 : v < 0 ? -1 : 0;
}
bool on_segment(point p, point q, point r) {
    return side(p, q, r) == 0 && min(p.x, q.x) <= r.x && r.x <= max(p.x, q.x) &&
           min(p.y, q.y) <= r.y && r.y <= max(p.y, q.y);
}
bool meets(point a, point b, point c, point d) {
    if (side(a, b, c) * side(a, b, d) < 0 && side(c, d, a) * side(c, d, b) < 0) return true;
    return on_segment(a, b, c) || on_segment(a, b, d) || on_segment(c, d, a) || on_segment(c, d, b);
}

int main() {
    for (long long lim : {3LL, 1000LL, 1000000LL, 1000000000LL}) {
        auto any = [&] { return point(rnd(-lim, lim), rnd(-lim, lim)); };
        for (int it = 0; it < 20000; it++) {
            point a = any(), b = any(), c = any(), d = any();
            CHECK(segment_intersection(a, b, c, d) == meets(a, b, c, d));
        }
        for (int it = 0; it < 2000; it++) {
            vector<point> pts(rnd(1, 30));
            for (auto &p : pts) p = any();
            if (it % 5 == 0) for (auto &p : pts) p.y = p.x; // all on one line
            auto hull = pts;
            convexhull(hull);
            int h = hull.size();
            for (auto &v : hull) CHECK(count(pts.begin(), pts.end(), v) && count(hull.begin(), hull.end(), v) == 1);
            if (h == 1) for (auto &p : pts) CHECK(p == hull[0]);
            if (h == 2) for (auto &p : pts) CHECK(on_segment(hull[0], hull[1], p));
            if (h >= 3)
                for (int i = 0; i < h; i++) {
                    CHECK(side(hull[i], hull[(i + 1) % h], hull[(i + 2) % h]) < 0);
                    for (auto &p : pts) CHECK(side(hull[i], hull[(i + 1) % h], p) <= 0);
                }
        }
    }
    CHECK(dot(point(1, 2), point(3, 4)) == 11 && cross(point(1, 2), point(3, 4)) == -2);
    CHECK(fabs(length(point(3, 4)) - 5) < 1e-12);
    CHECK(fabs(angle_between(point(1, 0), point(0, 0), point(0, 1)) - acos(0.0)) < 1e-12);
}
