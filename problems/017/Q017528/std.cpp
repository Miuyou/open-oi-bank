#include <bits/stdc++.h>
using namespace std;
const int N = 210, M = 100010;
const long long inf = 1LL << 60;
int u[M], v[M], w[M], a[M], cnt[M];
bool off[M];
long long d[N][N], l[N], r[N], ans[M];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> u[i] >> v[i] >> w[i];
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i];
        off[a[i]] = 1;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            d[i][j] = i == j ? 0 : inf;
    for (int i = 1; i <= m; ++i)
    {
        if (off[i])
            continue;
        auto &s = d[u[i]][v[i]];
        s = min(s, 1LL * w[i]);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for (int t = q; t; --t)
    {
        int h = a[t];
        for (int i = 1; i <= n; ++i)
        {
            l[i] = d[i][u[h]];
            r[i] = d[v[h]][i];
            for (int j = i + 1; j <= n; ++j)
            {
                if (d[i][j] == inf || d[j][i] == inf)
                    continue;
                ++cnt[t];
                ans[t] += d[i][j] + d[j][i];
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            if (l[i] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
                if (r[j] != inf)
                    d[i][j] = min(d[i][j], l[i] + w[h] + r[j]);
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << cnt[i] << " " << ans[i] << "\n";
}
