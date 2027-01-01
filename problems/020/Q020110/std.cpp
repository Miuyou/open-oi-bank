#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100010;
const int vx[4] = {1, 0, -1, 0}, vy[4] = {0, 1, 0, -1};
int d[N], turn[N], to[N], seen[N][4];
struct Point
{
    ll x, y;
};
int main()
{
    int n;
    ll k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> turn[i] >> to[i];
    vector<Point> p;
    int u = 1, dir = 0, start = -1;
    ll x = 0, y = 0, dx = 0, dy = 0;
    while (true)
    {
        int t = p.size();
        if (!u || t == k)
        {
            p.push_back({x, y});
            break;
        }
        if (seen[u][dir])
        {
            start = seen[u][dir] - 1;
            dx = x - p[start].x;
            dy = y - p[start].y;
            break;
        }
        seen[u][dir] = t + 1;
        p.push_back({x, y});
        x += d[u] * vx[dir];
        y += d[u] * vy[dir];
        dir = (dir + turn[u]) % 4;
        u = to[u];
    }
    int len = p.size();
    if (!dx && !dy)
    {
        set<pair<ll, ll>> all;
        for (auto [a, b] : p)
            all.insert({a, b});
        cout << all.size() << "\n";
        return 0;
    }
    if (dx == 0)
    {
        swap(dx, dy);
        for (auto &t : p)
            swap(t.x, t.y);
    }
    if (dx < 0)
    {
        dx = -dx;
        for (auto &t : p)
            t.x = -t.x;
    }
    vector<array<ll, 4>> seg;
    for (int i = 0; i < len; ++i)
    {
        ll hi = i >= start ? (k - i) / (len - start) : 0;
        ll a = p[i].x, b = p[i].y, t = a / dx;
        if (a % dx < 0)
            --t;
        seg.push_back({a - t * dx, b - t * dy, t, t + hi});
    }
    sort(seg.begin(), seg.end());
    ll ans = 0, endpos = 0;
    for (int i = 0; i < len; ++i)
    {
        auto [a, b, l, r] = seg[i];
        if (!i || a != seg[i - 1][0] || b != seg[i - 1][1])
            endpos = l - 1;
        if (r > endpos)
        {
            ans += r - max(l - 1, endpos);
            endpos = r;
        }
    }
    cout << ans << "\n";
}
