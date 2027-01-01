#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Wide = __int128_t;
const int N = 100000 + 10;
struct Point
{
    ll x, y;
    Point operator-(Point b) const { return {x - b.x, y - b.y}; }
};
Wide cross(Point a, Point b) { return Wide(a.x) * b.y - Wide(a.y) * b.x; }
Wide dot(Point a, Point b) { return Wide(a.x) * b.x + Wide(a.y) * b.y; }
struct Circle
{
    ll x, y, d;
    Wide r;
    Point dir(Point p) const { return {p.x * d - x, p.y * d - y}; }
    Wide dist(Point p) const
    {
        Point v = dir(p);
        return dot(v, v);
    }
};
Point a[N], p[N];
int n, ans[N];
mt19937 rng(random_device{}());

Circle through(Point s, Point t, Point u)
{
    Point b = t - s, c = u - s;
    ll d = 2 * cross(b, c), h = dot(b, b), k = dot(c, c);
    ll x = s.x * d + h * c.y - k * b.y, y = s.y * d + b.x * k - c.x * h;
    if (d < 0)
        d = -d, x = -x, y = -y;
    Circle v = {x, y, d, 0};
    v.r = v.dist(s);
    return v;
}

Circle solve(int skip)
{
    int m = 0;
    for (int i = 1; i <= n; ++i)
        if (i != skip)
            p[++m] = a[i];
    shuffle(p + 1, p + m + 1, rng);
    Circle v = {0, 0, 1, -1};
    for (int i = 1; i <= m; ++i)
    {
        if (v.dist(p[i]) <= v.r)
            continue;
        v = {p[i].x, p[i].y, 1, 0};
        for (int j = 1; j < i; ++j)
        {
            if (v.dist(p[j]) <= v.r)
                continue;
            v = {p[i].x + p[j].x, p[i].y + p[j].y, 2, 0};
            v.r = v.dist(p[i]);
            for (int k = 1; k < j; ++k)
                if (v.dist(p[k]) > v.r)
                    v = through(p[i], p[j], p[k]);
        }
    }
    return v;
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y;
    Circle v = solve(0);
    if (v.r)
    {
        int s = 1, l = 0, r = 0;
        while (v.dist(a[s]) != v.r)
            ++s;
        Point u = v.dir(a[s]);
        for (int i = 1; i <= n; ++i)
        {
            if (v.dist(a[i]) != v.r)
                continue;
            Point t = v.dir(a[i]);
            Wide z = cross(u, t);
            if (!z && dot(u, t) < 0)
            {
                l = i;
                r = 0;
                break;
            }
            if (z > 0 && (!l || cross(v.dir(a[l]), t) > 0))
                l = i;
            if (z < 0 && (!r || cross(v.dir(a[r]), t) < 0))
                r = i;
        }
        for (int i : {s, l, r})
        {
            if (!i)
                continue;
            Circle w = solve(i);
            ans[i] = w.dist(a[i]) > w.r;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}
