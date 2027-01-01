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
    ll ans = 0;
    for (int i = 0; i < len; ++i)
    {
        ll hi = start >= 0 && i >= start ? (k - i) / (len - start) : 0;
        if (!dx && !dy)
        {
            if (!p[i].x && !p[i].y)
                ans += hi + 1;
            continue;
        }
        ll v = dx ? dx : dy, z = dx ? p[i].x : p[i].y;
        if (z % v)
            continue;
        ll j = -z / v;
        if (j >= 0 && j <= hi && p[i].x + j * dx == 0 && p[i].y + j * dy == 0)
            ++ans;
    }
    cout << ans << "\n";
}
