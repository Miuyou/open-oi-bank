#include <bits/stdc++.h>
using namespace std;
struct Point
{
    long long x, y, z;
    void read()
    {
        cin >> x >> y >> z;
    }
    Point operator-(Point b) const
    {
        return {x - b.x, y - b.y, z - b.z};
    }
};
long long dot(Point a, Point b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Point cross(Point a, Point b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
using i128 = __int128;
int main()
{
    Point a, u, v, w, t;
    a.read();
    u.read();
    v.read();
    w.read();
    u = u - a;
    v = v - a;
    w = w - a;
    Point b = cross(v, w), c = cross(w, u), d = cross(u, v);
    long long det = dot(u, b);
    int n;
    cin >> n;
    while (n--)
    {
        t.read();
        Point x = t - a;
        i128 ans = (i128)det * dot(x, x) - (i128)dot(u, u) * dot(x, b) - (i128)dot(v, v) * dot(x, c) - (i128)dot(w, w) * dot(x, d);
        if (det < 0)
            ans = -ans;
        puts(ans < 0 ? "IN" : ans == 0 ? "ON"
                                       : "OUT");
    }
}
