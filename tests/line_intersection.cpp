// Whole-number input is compared with an exact check; crossing points must lie
// on both lines.
#include "../geometry/line_intersection.cpp"
#include "test.h"

typedef long long ll;
struct P { ll x, y; };
ll turn(P p, P q, P r) { return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x); }
int sgn(ll v) { return (v > 0) - (v < 0); }
bool on_segment(P p, P q, P r) {
    return turn(p, q, r) == 0 && min(p.x, q.x) <= r.x && r.x <= max(p.x, q.x) &&
           min(p.y, q.y) <= r.y && r.y <= max(p.y, q.y);
}
bool meets(P a, P b, P c, P d) {
    if (sgn(turn(a, b, c)) * sgn(turn(a, b, d)) < 0 && sgn(turn(c, d, a)) * sgn(turn(c, d, b)) < 0) return true;
    return on_segment(a, b, c) || on_segment(a, b, d) || on_segment(c, d, a) || on_segment(c, d, b);
}
point real(P p) { return point(p.x, p.y); }
double off_line(point a, point b, point r) { // distance from r to the line a-b
    return fabs(cross(b - a, r - a)) / hypot(b.x - a.x, b.y - a.y);
}

int main() {
    for (ll lim : {3LL, 1000LL, 1000000LL}) {
        auto any = [&] { return P{rnd(-lim, lim), rnd(-lim, lim)}; };
        for (int it = 0; it < 30000; it++) {
            P a = any(), b = any(), c = any(), d = any();
            ll det = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
            point r;
            int got = seg_seg_intersection(real(a), real(b), real(c), real(d), r);
            CHECK(got == (!meets(a, b, c, d) ? 0 : det ? 1 : -1));
            if (det == 0) {
                if ((a.x != b.x || a.y != b.y) && (c.x != d.x || c.y != d.y))
                    CHECK(line_line_intersection(real(a), real(b), real(c), real(d), r) == (turn(a, b, c) ? 0 : -1));
                continue;
            }
            if (got == 1)
                CHECK(off_line(real(a), real(b), r) < 1e-6 && off_line(real(c), real(d), r) < 1e-6);
            CHECK(line_line_intersection(real(a), real(b), real(c), real(d), r) == 1);
            // Nearly parallel lines can meet far away, so allow for the size of r.
            double tol = 1e-9 * (lim + fabs(r.x) + fabs(r.y));
            CHECK(off_line(real(a), real(b), r) < tol && off_line(real(c), real(d), r) < tol);
        }
    }
}
