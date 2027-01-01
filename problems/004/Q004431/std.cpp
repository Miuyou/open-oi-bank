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
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
int main()
{
    int n;
    point a, b, c;
    cin >> n;
    read(a);
    b = a;
    long long p = 0, q = 0;
    bool ok = true;
    for (int i = 2; i <= n; ++i)
    {
        read(c);
        if (same(c, a) || same(c, b))
            continue;
        if (same(a, b))
        {
            b = c;
            continue;
        }
        long long x = dot(c, a, b), y = cross(a, b, c);
        if (!y)
            ok = false;
        else if (!q)
            p = x, q = y;
        else if ((__int128)p * y != (__int128)q * x)
            ok = false;
    }
    if (!ok)
        puts("None");
    else
        puts(q ? "One" : "Many");
}
