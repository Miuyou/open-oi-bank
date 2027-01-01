#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Info
{
    long long len, cnt;
};
vector<pair<int, int>> g[N], tree[N];
int x[N], y[N], w[N], a[N], dfn[N], low[N], id[N], tot, timer;
bool cut[N];
Info f[N][2], ans;
void dfs(int u, int p)
{
    dfn[u] = low[u] = ++timer;
    for (auto [v, i] : g[u])
    {
        if (i == p)
            continue;
        if (!dfn[v])
        {
            dfs(v, i);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u])
                cut[i] = true;
        }
        else
            low[u] = min(low[u], dfn[v]);
    }
}
void mark(int u)
{
    id[u] = tot;
    ++f[tot][a[u]].cnt;
    for (auto [v, i] : g[u])
        if (!cut[i] && !id[v])
            mark(v);
}
void update(Info &b, Info t)
{
    if (!t.cnt)
        return;
    if (t.len > b.len)
        b = t;
    else if (t.len == b.len)
        b.cnt += t.cnt;
}
void join(Info l, Info r)
{
    if (l.cnt && r.cnt)
        update(ans, {l.len + r.len, l.cnt * r.cnt});
}
void solve(int u, int p)
{
    join(f[u][0], f[u][1]);
    for (auto [v, c] : tree[u])
    {
        if (v == p)
            continue;
        solve(v, u);
        for (int b = 0; b < 2; ++b)
        {
            f[v][b].len += c;
            join(f[u][1 - b], f[v][b]);
        }
        for (int b = 0; b < 2; ++b)
            update(f[u][b], f[v][b]);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        g[x[i]].push_back({y[i], i});
        g[y[i]].push_back({x[i], i});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
    {
        if (!id[i])
        {
            ++tot;
            mark(i);
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        if (cut[i])
        {
            int u = id[x[i]], v = id[y[i]];
            tree[u].push_back({v, w[i]});
            tree[v].push_back({u, w[i]});
        }
    }
    solve(1, 0);
    cout << ans.len << " " << ans.cnt;
}
