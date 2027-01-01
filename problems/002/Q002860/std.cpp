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
int rep[N];
vector<int> g[N], leaf;
void collect(int x, int fa)
{
    if (g[x].size() == 1)
        leaf.push_back(rep[x]);
    for (int y : g[x])
    {
        if (y != fa)
            collect(y, x);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    build(n);
    for (int i = 1; i <= n; ++i)
    {
        rep[id[i]] = i;
        for (auto e : v[i])
        {
            if (cut[e.id])
                g[id[i]].push_back(id[e.y]);
        }
    }
    collect(1, 0);
    if (leaf.size() % 2)
        leaf.push_back(leaf[0]);
    int k = (int)leaf.size() / 2;
    printf("%d\n", k);
    for (int i = 0; i < k; ++i)
        printf("%d %d\n", leaf[i], leaf[i + k]);
}
