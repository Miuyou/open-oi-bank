#include <bits/stdc++.h>
using namespace std;
const int N = 10;
int n, k, best = -1;
bool a[N][N], b[N][N], vis[N];
int da[N], db[N], x[N], y[N], p[N], ans[N];
void read(bool g[][N], int d[], int m)
{
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u][v] = g[v][u] = true;
        d[u]++;
        d[v]++;
    }
}
void dfs(int i)
{
    if (i > n)
    {
        int t = 0;
        while (t < k && p[x[t + 1]] == y[t + 1])
            ++t;
        if (t > best)
        {
            best = t;
            copy(p + 1, p + n + 1, ans + 1);
        }
        return;
    }
    for (int j = 1; j <= n; ++j)
    {
        if (vis[j] || da[i] != db[j])
            continue;
        bool ok = true;
        for (int u = 1; u < i; ++u)
        {
            if (a[u][i] != b[p[u]][j])
            {
                ok = false;
                break;
            }
        }
        if (!ok)
            continue;
        p[i] = j;
        vis[j] = true;
        dfs(i + 1);
        vis[j] = false;
        if (best == k)
            return;
    }
}
int main()
{
    int m1, m2;
    cin >> n >> m1 >> m2 >> k;
    read(a, da, m1);
    read(b, db, m2);
    for (int i = 1; i <= k; ++i)
        cin >> x[i] >> y[i];
    dfs(1);
    cout << best << "\n";
    if (best >= 0)
        for (int i = 1; i <= n; ++i)
            cout << ans[i] << (i == n ? '\n' : ' ');
}
