#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, dfn[N], low[N], tot, c[N], cnt;
struct edge
{
    int y, id;
};
vector<edge> v[N];
bool cut[M];
void dfs(int x, int from)
{
    dfn[x] = low[x] = ++tot;
    for (auto [y, id] : v[x])
    {
        if (id == from)
            continue;
        if (!dfn[y])
        {
            dfs(y, id);
            low[x] = min(low[x], low[y]);
            if (low[y] > dfn[x])
                cut[id] = 1;
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
}
void paint(int x)
{
    c[x] = cnt;
    for (auto [y, id] : v[x])
        if (!cut[id] && !c[y])
            paint(y);
}
vector<int> g[N];
void build()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            ++cnt;
            paint(i);
        }
    for (int x = 1; x <= n; ++x)
        for (auto [y, id] : v[x])
            if (cut[id])
                g[c[x]].push_back(c[y]);
}

int d[N];
void work(int x, int fa)
{
    for (int y : g[x])
        if (y != fa)
        {
            d[y] = d[x] + 1;
            work(y, x);
        }
}
int main()
{
    build();
    work(1, 0);
    int p = max_element(d + 1, d + cnt + 1) - d;
    d[p] = 0;
    work(p, 0);
    cout << *max_element(d + 1, d + cnt + 1);
}
