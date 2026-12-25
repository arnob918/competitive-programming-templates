// Integer points: cross and dot products, segment intersection, convex hull.
// Exact for coordinates up to 10^9 in absolute value. Hull O(n log n).
// Credit: convexhull() is adapted from cp-algorithms (CC BY-SA 4.0),
// https://cp-algorithms.com/geometry/convex-hull.html
// segment_intersection() follows the well-known GeeksforGeeks version.
#include <bits/stdc++.h>
using namespace std;

struct point{
    long long int x, y;
    point(){}
    
    point(long long int qx, long long int qy) {x = qx, y = qy;}
    
    void read(){
		scanf("%lld %lld", &x, &y);
	}
} origin = point(0, 0);

point operator+(const point &u, const point &v) {return point(u.x + v.x, u.y + v.y);}
point operator-(const point &u, const point &v) {return point(u.x - v.x, u.y - v.y);}
point operator*(const point &u, const point &v) {return point(u.x * v.x - u.y * v.y, u.x * v.y + v.x * u.y);} //complex numbers  multiplication
point operator*(const point &u, long long int v) {return point(u.x*v, u.y*v);}
point operator*(long long int v, const point &u) {return point(u.x*v, u.y*v);}
bool operator != (const point &u, const point &v) {return !((u.x == v.x) && (u.y == v.y));}
bool operator == (const point &u, const point &v) {return ((u.x == v.x) && (u.y == v.y));}


bool operator < (const point &u, const point &v) {return u.x<v.x || (u.x==v.x && u.y<v.y);}

double length(point u){return sqrt(u.x*u.x*1.0 + u.y*u.y*1.0);}
double arg(point u){ assert(u != origin); return atan2(u.y, u.x);}

double angle_between(point l, point m, point r) {return abs(remainder(arg(l-m) - arg(r-m), 2.0 * acos(-1.0))); }//in radian

long long int dot(point u, point v) {return u.x * v.x + u.y * v.y;}
long long int cross(point u, point v) {return u.x * v.y - u.y * v.x;}
long long int cross3(point a, point b, point c){
	return a.x*(b.y-c.y)+b.x*(c.y-a.y)+c.x*(a.y-b.y);
}

bool onSegment(point p, point q, point r)
{
    if (q.x <= max(p.x, r.x) && q.x >= min(p.x, r.x) &&
        q.y <= max(p.y, r.y) && q.y >= min(p.y, r.y))
       return true;
 
    return false;
}
 
int orientation(point p, point q, point r)
{
    long long val = (q.y - p.y) * (r.x - q.x) -
              (q.x - p.x) * (r.y - q.y);
 
    if (val == 0) return 0;
 
    return (val > 0)? 1: 2;
}
 
// True if the segments share at least one point, including touching ends.
bool segment_intersection(point p1, point q1, point p2, point q2)
{
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);
 
    if (o1 != o2 && o3 != o4)
        return true;
 
    if (o1 == 0 && onSegment(p1, p2, q1)) return true;
 
    if (o2 == 0 && onSegment(p1, q2, q1)) return true;
 
    if (o3 == 0 && onSegment(p2, p1, q2)) return true;
 
    if (o4 == 0 && onSegment(p2, q1, q2)) return true;
 
    return false; 
}

// Replaces a with its hull in clockwise order, without points inside an edge.
void convexhull(vector<point>& a) {
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return;

    point p1 = a[0], p2 = a.back();
    vector<point> up, down;
    up.push_back(p1);
    down.push_back(p1);
    for (int i = 1; i < (int)a.size(); i++) {
        if (i == (int)a.size() - 1 || cross3(p1, a[i], p2) < 0) {
            while (up.size() >= 2 && cross3(up[up.size()-2], up[up.size()-1], a[i])>=0)
                up.pop_back();
            up.push_back(a[i]);
        }
        if (i == (int)a.size() - 1 || cross3(p1, a[i], p2)>0) {
            while(down.size() >= 2 && cross3(down[down.size()-2], down[down.size()-1], a[i])<=0)
                down.pop_back();
            down.push_back(a[i]);
        }
    }

    a.clear();
    for (int i = 0; i < (int)up.size(); i++)
        a.push_back(up[i]);
    for (int i = down.size() - 2; i > 0; i--)
        a.push_back(down[i]);
}
