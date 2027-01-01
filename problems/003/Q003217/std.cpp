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
int sign(Point a, Point b, Point c, Point d)
{
    long long v = dot(cross(b - a, c - a), d - a);
    return (v > 0) - (v < 0);
}
int main()
{
    Point a, b, c, d, p;
    a.read();
    b.read();
    c.read();
    d.read();
    int n, t = sign(a, b, c, d);
    cin >> n;
    while (n--)
    {
        p.read();
        int v = 1;
        v = min(v, t * sign(p, b, c, d));
        v = min(v, t * sign(a, p, c, d));
        v = min(v, t * sign(a, b, p, d));
        v = min(v, t * sign(a, b, c, p));
        puts(v < 0 ? "OUT" : v == 0 ? "ON"
                                    : "IN");
    }
}
