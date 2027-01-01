#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
bool operator==(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> hull(vector<point> a)
{
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return a;
    vector<point> b;
    for (int k = 0; k < 2; ++k)
    {
        int s = b.size();
        for (point p : a)
        {
            int t = b.size();
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) <= 0)
            {
                b.pop_back();
                --t;
            }
            b.push_back(p);
        }
        b.pop_back();
        reverse(a.begin(), a.end());
    }
    return b;
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
}
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool cut(point a, point b, point c, point d)
{
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}
bool hit(point a, point b, point c, point d)
{
    if (on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b))
        return true;
    return cut(a, b, c, d);
}
bool inside(const vector<point> &a, point p)
{
    if (a.size() <= 2)
        return on(a[0], a.back(), p);
    point u = a.back();
    for (point v : a)
    {
        if (cross(u, v, p) < 0)
            return false;
        u = v;
    }
    return true;
}
bool solve(const vector<point> &a, const vector<point> &b)
{
    if (inside(a, b[0]) || inside(b, a[0]))
        return false;
    point u = a.back();
    for (point v : a)
    {
        point p = b.back();
        for (point q : b)
        {
            if (hit(u, v, p, q))
                return false;
            p = q;
        }
        u = v;
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<point> a(n), b(m);
    for (point &p : a)
        read(p);
    for (point &p : b)
        read(p);
    cout << (solve(hull(a), hull(b)) ? "YES" : "NO");
}
