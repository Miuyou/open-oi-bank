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
point operator-(point a, point b)
{
    return {a.x - b.x, a.y - b.y};
}
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
}
struct frac
{
    long long a, b;
};
bool operator<(frac x, frac y)
{
    return (__int128)x.a * y.b < (__int128)y.a * x.b;
}
int main()
{
    int n;
    point a, b, c, d;
    cin >> n;
    read(a);
    read(b);
    point u = b - a;
    long long len = dot(a, b, b);
    frac l = {0, 1}, r = {1, 1};
    bool ok = true;
    for (int i = 1; i < n; ++i)
    {
        read(c);
        read(d);
        if (!len)
        {
            if (!on(c, d, a))
                ok = false;
            continue;
        }
        point v = d - c, w = c - a;
        long long z = cross(u, v), x = cross(w, v), y = cross(w, u);
        if (z)
        {
            if (z < 0)
                z = -z, x = -x, y = -y;
            if (y < 0 || y > z)
                ok = false;
            l = max(l, frac{x, z});
            r = min(r, frac{x, z});
        }
        else if (y)
            ok = false;
        else
        {
            long long p = dot(a, b, c), q = dot(a, b, d);
            l = max(l, frac{min(p, q), len});
            r = min(r, frac{max(p, q), len});
        }
    }
    if (!ok || r < l)
        puts("Empty");
    else
        puts(len && l < r ? "Segment" : "Point");
}
