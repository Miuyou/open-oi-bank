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
int blk[N], r[N], child[M], cnt;
void dfs(int x, int pre)
{
    blk[x] = cnt;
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
                child[e.id] = y;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    r[x] = tim;
}
bool inside(int x, int y)
{
    return dfn[x] <= dfn[y] && dfn[y] <= r[x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (dfn[i])
            continue;
        cnt++;
        dfs(i, 0);
    }
    while (q--)
    {
        int i, a, b;
        scanf("%d%d%d", &i, &a, &b);
        int x = child[i];
        bool ok = blk[a] == blk[b] && (!x || inside(x, a) == inside(x, b));
        puts(ok ? "YES" : "NO");
    }
}
