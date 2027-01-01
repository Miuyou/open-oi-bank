#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
void box(point *a)
{
    long long x[2], y[2];
    scanf("%lld%lld%lld%lld", x, y, x + 1, y + 1);
    for (int i = 0; i < 4; ++i)
        a[i] = {x[i / 2], y[i % 2]};
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a[4], b[4], c[4];
        box(a), box(b), box(c);
        long long l = LLONG_MAX, r = LLONG_MIN;
        for (auto p : a)
            for (auto u : b)
                for (auto v : c)
                {
                    long long f = cross(p, u, v);
                    l = min(l, f);
                    r = max(r, f);
                }
        printf("%d %d %d\n", r > 0, l < 0, l <= 0 && r >= 0);
    }
}
