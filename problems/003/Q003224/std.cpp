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
int main()
{
    long long r, s;
    Point a, b, c, d;
    cin >> r >> s;
    a.read();
    b.read();
    c.read();
    d.read();
    Point p = a - c, q = b - d, v = q - p;
    long long x = dot(p, p), y = dot(q, q), u = dot(v, v), t = -dot(p, v);
    long long l = (r - s) * (r - s), h = (r + s) * (r + s);
    bool ok = max(x, y) >= l;
    if (0 < t && t < u)
        ok &= (__int128)u * (x - h) <= (__int128)t * t;
    else
        ok &= min(x, y) <= h;
    cout << (ok ? "YES" : "NO") << "\n";
}
