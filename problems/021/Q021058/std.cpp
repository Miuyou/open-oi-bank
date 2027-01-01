#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    point operator-(point b) const
    {
        return {x - b.x, y - b.y};
    }
};
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
long long dot(point a, point b)
{
    return a.x * b.x + a.y * b.y;
}
struct frac
{
    long long a, b;
    bool operator<(frac x) const
    {
        return a * x.b < x.a * b;
    }
};
struct event
{
    frac x;
    int d;
    bool operator<(const event &b) const
    {
        return x < b.x;
    }
} e[400010];
int m;
void add(long long l, long long r, long long den)
{
    e[++m] = {{l, den}, 1};
    e[++m] = {{r, den}, -1};
}
int main()
{
    int n, k;
    point a, b, c, d;
    cin >> n >> k >> a.x >> a.y >> b.x >> b.y;
    point u = b - a;
    long long len = dot(u, u);
    for (int i = 1; i <= n; ++i)
    {
        cin >> c.x >> c.y >> d.x >> d.y;
        if (!len)
            continue;
        point v = d - c, w = c - a;
        long long den = cross(u, v), p = cross(w, v), q = cross(w, u);
        if (den)
        {
            if (den < 0)
            {
                den = -den;
                p = -p;
                q = -q;
            }
            if (p > 0 && p <= den && q >= 0 && q <= den)
                add(p, p, den);
        }
        else if (!q)
        {
            long long l = dot(w, u), r = dot(d - a, u);
            if (l > r)
                swap(l, r);
            l = max(l, 0LL);
            r = min(r, len);
            if (l <= r && r > 0)
                add(l, r, len);
        }
    }
    sort(e + 1, e + m + 1);
    int cur = 0, ans = 0, one = 0;
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        int s = 0, t = 0;
        while (r <= m && !(e[l].x < e[r].x))
        {
            if (e[r].d == 1)
                ++s;
            else
                ++t;
            ++r;
        }
        if (cur < k && cur + s >= k)
        {
            ++ans;
            if (cur + s - t < k)
                ++one;
        }
        cur += s - t;
    }
    cout << ans << " " << one;
}
