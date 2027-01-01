#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> e[N];
int u[N], t[N];
long long f[N], g[N];
void dfs(int x, int fa, long long d[])
{
    for (auto [y, w] : e[x])
    {
        if (y == fa)
            continue;
        d[y] = d[x] + w;
        dfs(y, x, d);
    }
}
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        e[x].push_back({y, w});
        e[y].push_back({x, w});
    }
    for (int i = 1; i <= k; ++i)
        cin >> u[i] >> t[i];
    dfs(1, 0, f);
    int a = 1;
    for (int i = 2; i <= k; ++i)
        if (f[u[i]] + t[i] > f[u[a]] + t[a])
            a = i;
    f[u[a]] = 0;
    dfs(u[a], 0, f);
    int b = 0;
    for (int i = 1; i <= k; ++i)
    {
        if (i == a)
            continue;
        if (!b || f[u[i]] + t[i] > f[u[b]] + t[b])
            b = i;
    }
    if (!b)
        b = a;
    dfs(u[b], 0, g);
    long long ans = LLONG_MAX;
    int id = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x, h;
        cin >> x >> h;
        long long z = max(f[x] + t[a], g[x] + t[b]) + h;
        if (z < ans)
        {
            ans = z;
            id = i;
        }
    }
    cout << ans << " " << id;
}
