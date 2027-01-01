#include <bits/stdc++.h>
using namespace std;
const int N = 400010, mod = 1000000007;
vector<int> g[N], h[N], ord;
int vis[N], id[N], tot;
void add(int u, int v)
{
    g[u].push_back(v);
    h[v].push_back(u);
}
void dfs(int u)
{
    vis[u] = 1;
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
void build(int n)
{
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
            dfs(i);
    reverse(ord.begin(), ord.end());
    for (int u : ord)
    {
        if (!id[u])
        {
            ++tot;
            mark(u);
        }
    }
}
int in[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int s, x;
        cin >> s;
        while (s--)
        {
            cin >> x;
            add(x, n + i);
        }
        cin >> s;
        while (s--)
        {
            cin >> x;
            add(n + i, x);
        }
    }
    build(n + m);
    for (int i = 1; i <= n; ++i)
        ++cnt[id[i]];
    for (int i = 1; i <= n + m; ++i)
    {
        for (int v : g[i])
            if (id[v] != id[i])
                ++in[id[v]];
    }
    int ans = 0;
    long long ways = 1;
    for (int i = 1; i <= tot; ++i)
    {
        if (!in[i])
        {
            ++ans;
            ways = ways * cnt[i] % mod;
        }
    }
    cout << ans << " " << ways;
}
