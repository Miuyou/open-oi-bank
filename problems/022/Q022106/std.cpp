#include <bits/stdc++.h>
using namespace std;
const int M = 1000010;
const long long inf = 1LL << 60;
long long f[M][2], g[M][2], suf[M];
int main()
{
    int n, m, a, b, c, v;
    cin >> n >> m;
    cin >> a >> b >> c >> v;
    for (int y = 1; y <= m; ++y)
    {
        f[y][0] = f[y][1] = -inf;
        if (min(a, b) <= y && y <= max(a, b))
            f[y][0] = -1LL * c * abs(y - a);
    }
    for (int i = 2; i <= n; ++i)
    {
        long long z = -inf;
        for (int y = m; y >= 1; --y)
        {
            suf[y] = z;
            z = max(z, f[y][0]);
            if (f[y][1] != -inf)
                z = max(z, f[y][1] + v);
        }
        cin >> a >> b >> c >> v;
        long long pre = -inf;
        for (int x = 1; x <= m; ++x)
        {
            g[x][0] = g[x][1] = -inf;
            long long t = max(f[x][0], f[x][1]);
            if (min(a, b) <= x && x <= max(a, b))
            {
                long long w = 1LL * c * abs(a - x);
                long long best = max(t, suf[x]);
                if (best != -inf)
                    g[x][0] = best - w;
                if (pre != -inf)
                    g[x][1] = pre - w;
            }
            pre = max(pre, t);
        }
        memcpy(f + 1, g + 1, m * sizeof f[0]);
    }
    long long ans = -inf;
    for (int x = 1; x <= m; ++x)
        ans = max({ans, f[x][0], f[x][1]});
    cout << ans;
}
