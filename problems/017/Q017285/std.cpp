#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int x[16], l[16], r[16], w[16];
long long d[210][210], f[1 << 15][16];
int main()
{
    int n, m, k, T;
    cin >> n >> m >> k >> T;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            d[i][j] = i == j ? 0 : inf;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        d[u][v] = d[v][u] = min(d[u][v], 1LL * c);
    }
    for (int h = 1; h <= n; ++h)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][h] + d[h][j]);
    x[0] = 1;
    for (int i = 1; i <= k; ++i)
        cin >> x[i] >> l[i] >> r[i] >> w[i];
    for (int s = 0; s < (1 << k); ++s)
        fill(f[s], f[s] + k + 1, inf);
    f[0][0] = 0;
    int ans = 0;
    long long best = 0;
    for (int s = 0; s < (1 << k); ++s)
    {
        int sum = 0;
        for (int i = 1; i <= k; ++i)
            if (s >> (i - 1) & 1)
                sum += w[i];
        for (int i = 0; i <= k; ++i)
            if (f[s][i] != inf)
            {
                long long z = f[s][i] + d[x[i]][1];
                if (z <= T && (sum > ans || (sum == ans && z < best)))
                    ans = sum, best = z;
                for (int j = 1; j <= k; ++j)
                    if (!(s >> (j - 1) & 1))
                    {
                        long long t = max(1LL * l[j], f[s][i] + d[x[i]][x[j]] + 1);
                        int u = s | (1 << (j - 1));
                        if (t <= r[j])
                            f[u][j] = min(f[u][j], t);
                    }
            }
    }
    cout << ans << " " << best;
}
