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
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
point a[200005], p[200005];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    sort(a, a + n);
    for (int i = 0; i < n; ++i)
    {
        if (i && a[i].x == a[i - 1].x)
            continue;
        while (m >= 2 && cross(p[m - 2], p[m - 1], a[i]) <= 0)
            --m;
        p[m++] = a[i];
    }
    while (q--)
    {
        long long t;
        scanf("%lld", &t);
        if (t < p[0].x || t > p[m - 1].x)
        {
            puts("IMPOSSIBLE");
            continue;
        }
        int i = lower_bound(p, p + m, point{t, 0}) - p;
        if (p[i].x == t)
        {
            printf("%lld/1\n", p[i].y);
            continue;
        }
        point l = p[i - 1], r = p[i];
        long long u = (r.x - t) * l.y + (t - l.x) * r.y, v = r.x - l.x;
        long long g = gcd(u, v);
        printf("%lld/%lld\n", u / g, v / g);
    }
}
