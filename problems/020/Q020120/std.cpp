#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
const long long inf = 1LL << 60;
int main()
{
    int n, k;
    cin >> n >> k;
    int cnt[60] = {};
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        for (int j = 0; j < 60; ++j)
            if ((x >> j) & 1)
                ++cnt[j];
    }
    long long ans = inf;
    int ways = 0;
    for (int mask = 0; mask < 64; ++mask)
    {
        int r = k;
        for (int j = 0; j < 6; ++j)
            r -= (mask >> j) & 1;
        if (r < 0 || r > 54)
            continue;
        int w[60];
        for (int j = 0; j < 60; ++j)
        {
            w[j] = 2;
            for (int h = 0; h < 6; ++h)
                if ((j >> h) & 1)
                    w[j] += w[h];
            if (j < 6 && ((mask >> j) & 1))
                w[j] = 1;
        }
        long long f[61];
        int g[61] = {};
        fill(f, f + r + 1, inf);
        f[0] = 0;
        g[0] = 1;
        for (int j = 0; j < 6; ++j)
            f[0] += 1LL * cnt[j] * w[j];
        for (int j = 6; j < 60; ++j)
        {
            for (int h = min(r, j - 5); h >= 0; --h)
            {
                long long cost = f[h] + 1LL * cnt[j] * w[j];
                if (h)
                {
                    long long use = f[h - 1] + cnt[j];
                    if (use < cost)
                    {
                        cost = use;
                        g[h] = g[h - 1];
                    }
                    else if (use == cost)
                        g[h] = (g[h] + g[h - 1]) % mod;
                }
                f[h] = cost;
            }
        }
        if (f[r] < ans)
        {
            ans = f[r];
            ways = 0;
        }
        if (f[r] == ans)
            ways = (ways + g[r]) % mod;
    }
    cout << ans << " " << ways << "\n";
}
