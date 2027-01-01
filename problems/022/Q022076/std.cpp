#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007, inf = 1000000001;
int n, m, c[N], id[N], tot, low[N], cnt[N];
bool vis[N], in[N];
vector<int> g[N], h[N], ord;
void dfs(int u)
{
    vis[u] = true;
    for (int v : g[u])
        if (!vis[v])
            dfs(v);
    ord.push_back(u);
}
void mark(int u)
{
    id[u] = tot;
    for (int v : h[u])
        if (!id[v])
            mark(v);
}
int main()
{
    cin >> n >> m;
    for (int i = 2; i <= n; ++i)
        cin >> c[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        h[v].push_back(u);
    }
    for (int i = 2; i <= n; ++i)
        if (!vis[i])
            dfs(i);
    reverse(ord.begin(), ord.end());
    for (int u : ord)
    {
        if (id[u])
            continue;
        ++tot;
        low[tot] = inf;
        mark(u);
    }
    for (int u = 2; u <= n; ++u)
    {
        for (int v : g[u])
            if (id[u] != id[v])
                in[id[v]] = true;
        if (c[u] == -1)
            continue;
        int x = id[u];
        if (c[u] < low[x])
        {
            low[x] = c[u];
            cnt[x] = 0;
        }
        if (c[u] == low[x])
            ++cnt[x];
    }
    long long ans = 0, ways = 1;
    for (int i = 1; i <= tot; ++i)
    {
        if (in[i])
            continue;
        if (!cnt[i])
        {
            cout << "-1 0";
            return 0;
        }
        ans += low[i];
        ways = ways * cnt[i] % mod;
    }
    cout << ans << " " << ways;
}
