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
    Point a, b, c, d;
    a.read();
    b.read();
    c.read();
    d.read();
    Point u = b - a, v = d - c, w = c - a, e = cross(u, v);
    long long x, y = dot(e, e);
    if (y)
    {
        x = dot(w, e);
        x *= x;
    }
    else
    {
        Point f = cross(w, u);
        x = dot(f, f);
        y = dot(u, u);
    }
    long long g = gcd(x, y);
    cout << x / g << " " << y / g << "\n";
}
