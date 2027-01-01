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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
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
point t[1005];
int n, q;
int locate(point p)
{
    int cnt = 0;
    for (int i = 0; i < n; ++i)
    {
        point a = t[i], b = t[(i + 1) % n];
        if (on(a, b, p))
            return 0;
        if (a.y > b.y)
            swap(a, b);
        if (a.y <= p.y && p.y < b.y && cross(a, b, p) > 0)
            ++cnt;
    }
    return cnt % 2 ? 1 : -1;
}
bool valid(point a, point b)
{
    for (int i = 0; i < n; ++i)
        if (hit(a, b, t[i], t[(i + 1) % n]))
            return false;
    return locate(a) > 0;
}
int main()
{
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        read(t[i]);
    while (q--)
    {
        point a, b;
        read(a);
        read(b);
        puts(valid(a, b) ? "YES" : "NO");
    }
}
