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
point a[1605], b[1605];
long long added(int i)
{
    point p = a[i], u = b[i] - p;
    long long g = gcd(abs(u.x), abs(u.y));
    if (!g)
    {
        for (int j = 1; j < i; ++j)
            if (on(a[j], b[j], p))
                return 0;
        return 1;
    }
    u.x /= g;
    u.y /= g;
    vector<pair<long long, long long>> seg;
    for (int j = 1; j < i; ++j)
    {
        point w = a[j] - p, v = b[j] - a[j];
        long long z = cross(u, v), x = cross(w, v), y = cross(w, u), l, r;
        if (z)
        {
            if (z < 0)
                z = -z, x = -x, y = -y;
            if (y < 0 || y > z || x % z)
                continue;
            l = r = x / z;
        }
        else
        {
            if (y)
                continue;
            point h = b[j] - p;
            l = u.x ? w.x / u.x : w.y / u.y;
            r = u.x ? h.x / u.x : h.y / u.y;
            if (l > r)
                swap(l, r);
        }
        l = max(l, 0LL);
        r = min(r, g);
        if (l <= r)
            seg.push_back({l, r});
    }
    sort(seg.begin(), seg.end());
    long long ans = g + 1, t = 0;
    for (auto [l, r] : seg)
    {
        ans -= max(0LL, r - max(l, t) + 1);
        t = max(t, r + 1);
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        read(a[i]);
        read(b[i]);
        ans += added(i);
    }
    cout << ans << '\n';
}
