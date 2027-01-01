#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 1 << 15;
const long long INF = 1LL << 60;
int w[N], mask[N];
long long f[M], g[M];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= k; ++i)
        mask[i] = 1 << (i - 1);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x <= k)
            mask[y] |= 1 << (x - 1);
        if (y <= k)
            mask[x] |= 1 << (y - 1);
    }
    int all = (1 << k) - 1;
    fill(g, g + all + 1, INF);
    for (int i = 1; i <= n; ++i)
    {
        if (w[i] >= 0)
            g[mask[i]] = min(g[mask[i]], 1LL * w[i]);
    }
    for (int i = 0; i < k; ++i)
    {
        for (int s = 0; s <= all; ++s)
        {
            if (s >> i & 1)
                g[s ^ (1 << i)] = min(g[s ^ (1 << i)], g[s]);
        }
    }
    for (int s = 1; s <= all; ++s)
    {
        f[s] = INF;
        for (int t = s; t; t = (t - 1) & s)
        {
            if (t & (s & -s))
                f[s] = min(f[s], g[t] + f[s ^ t]);
        }
    }
    cout << (f[all] == INF ? -1 : f[all]);
}
