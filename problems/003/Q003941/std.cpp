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
point a[200005], b[200005];
long long check(point t[], int n, point p)
{
    int l = 1, r = n - 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (t[mid].x < p.x)
            l = mid + 1;
        else
            r = mid;
    }
    return cross(t[l - 1], t[l], p);
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    for (int i = 0; i < m; ++i)
        read(b[i]);
    while (q--)
    {
        point p;
        read(p);
        if (p.x < a[0].x || p.x > a[n - 1].x)
        {
            puts("OUT");
            continue;
        }
        long long u = check(a, n, p), v = check(b, m, p);
        if (u < 0 || v > 0)
            puts("OUT");
        else if (!u || !v || p.x == a[0].x || p.x == a[n - 1].x)
            puts("ON");
        else
            puts("IN");
    }
}
