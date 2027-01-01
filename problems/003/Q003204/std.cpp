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
bool zero(Point a)
{
    return a.x == 0 && a.y == 0 && a.z == 0;
}
int main()
{
    Point a, b, c, d;
    a.read();
    b.read();
    c.read();
    d.read();
    Point u = b - a, v = d - c, w = c - a, t = cross(u, v);
    if (zero(t))
        cout << (zero(cross(u, w)) ? "SAME" : "PARALLEL");
    else
        cout << (dot(w, t) ? "SKEW" : "MEET");
}
