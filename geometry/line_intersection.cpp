// Where two lines or two segments meet, using real coordinates.
// For whole-number input that only needs yes or no, segment_intersection() in
// integer_geometry.cpp is exact up to larger coordinates.
// Credit: the return values of line_line_intersection() follow KACTL,
// https://github.com/kth-competitive-programming/kactl
#include <bits/stdc++.h>
using namespace std;

const double eps = 1e-9;

struct point{
	double x, y;
	point(double qx = 0, double qy = 0) : x(qx), y(qy) {}
};
point operator+(const point &u, const point &v) {return point(u.x + v.x, u.y + v.y);}
point operator-(const point &u, const point &v) {return point(u.x - v.x, u.y - v.y);}
point operator*(const point &u, double k) {return point(u.x * k, u.y * k);}
double cross(const point &u, const point &v) {return u.x * v.y - u.y * v.x;}

// Lines through a, b and through c, d, where a != b and c != d.
// Returns 1 and sets r if they meet at one point, 0 if they are parallel, and
// -1 if they are the same line.
int line_line_intersection(point a, point b, point c, point d, point &r){
	double det = cross(b - a, d - c);
	if(fabs(det) < eps) return fabs(cross(b - a, c - a)) < eps ? -1 : 0;
	r = a + (b - a) * (cross(c - a, d - c) / det);
	return 1;
}

// Segments a-b and c-d; a segment may be a single point.
// Returns 1 and sets r if they cross or touch without being parallel, 0 if they
// don't meet, and -1 if they are parallel and share at least one point.
int seg_seg_intersection(point a, point b, point c, point d, point &r){
	double det = cross(b - a, d - c);
	if(fabs(det) < eps){
		if(fabs(cross(b - a, c - a)) > eps || fabs(cross(d - c, a - c)) > eps) return 0;
		bool overlap = max(min(a.x, b.x), min(c.x, d.x)) <= min(max(a.x, b.x), max(c.x, d.x)) + eps
			&& max(min(a.y, b.y), min(c.y, d.y)) <= min(max(a.y, b.y), max(c.y, d.y)) + eps;
		return overlap ? -1 : 0;
	}
	// The segments meet at a + (b-a) * t/det = c + (d-c) * s/det.
	double t = cross(c - a, d - c), s = cross(c - a, b - a);
	if(det < 0) t = -t, s = -s, det = -det;
	if(t < -eps || t > det + eps || s < -eps || s > det + eps) return 0;
	r = a + (b - a) * (t / det);
	return 1;
}
