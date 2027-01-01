#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int dfn[N], low[N], tim;
bool cut[M];
int id[N], cnt;
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    for (auto e : v[x])
    {
        int y = e.y;
        if (e.id == pre)
            continue;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            if (low[y] > dfn[x])
                cut[e.id] = true;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
}
void paint(int x)
{
    id[x] = cnt;
    for (auto e : v[x])
    {
        if (!cut[e.id] && !id[e.y])
            paint(e.y);
    }
}
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[i])
            continue;
        cnt++;
        paint(i);
    }
}
int a[M], b[M], w[M], best[N], ans = -1;
vector<edge> g[N];
void solve(int x, int fa, int t, int mx)
{
    mx = max(mx, best[x]);
    if (x == t)
    {
        ans = mx;
        return;
    }
    for (auto e : g[x])
    {
        if (e.y != fa)
            solve(e.y, x, t, max(mx, w[e.id]));
    }
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
        v[a[i]].push_back({b[i], i});
        v[b[i]].push_back({a[i], i});
    }
    build(n);
    for (int i = 1; i <= m; ++i)
    {
        int x = id[a[i]], y = id[b[i]];
        if (x == y)
            best[x] = max(best[x], w[i]);
        else
        {
            g[x].push_back({y, i});
            g[y].push_back({x, i});
        }
    }
    solve(id[s], 0, id[t], 0);
    cout << ans;
}
