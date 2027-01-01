#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
int side(point a, point b, point p)
{
    long long d = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
    return (d > 0) - (d < 0);
}
long long pos(point a, point b, point p)
{
    return (p.x - a.x) * (b.x - a.x) + (p.y - a.y) * (b.y - a.y);
}
int type(point a, point b, point c, point d)
{
    if (a.x == b.x && a.y == b.y)
        return 0;
    int u = side(a, b, c), v = side(a, b, d);
    if (!u && !v)
    {
        long long l = pos(a, b, c), r = pos(a, b, d);
        if (l > r)
            swap(l, r);
        l = max(0LL, l);
        r = min(r, pos(a, b, b));
        if (l < r)
            return 2;
        return l == r && l > 0;
    }
    int x = side(c, d, a), y = side(c, d, b);
    return u * v <= 0 && x * y <= 0 && x != 0;
}
int main()
{
    int n, cnt[3] = {};
    point a, b, c, d;
    cin >> n >> a.x >> a.y >> b.x >> b.y;
    while (n--)
    {
        cin >> c.x >> c.y >> d.x >> d.y;
        ++cnt[type(a, b, c, d)];
    }
    cout << cnt[0] << " " << cnt[1] << " " << cnt[2];
}
