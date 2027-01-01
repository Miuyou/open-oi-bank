#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 200010;
int n, m, fa[N];
struct edge
{
    int x, y, w, id;
} a[M];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}

struct linkedge
{
    int y, id;
};
vector<linkedge> v[N];
int dfn[N], low[N], tot, ans[M];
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
                ans[id] = 2;
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i].x >> a[i].y >> a[i].w;
        a[i].id = i;
    }
    sort(a + 1, a + m + 1, cmp);
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        vector<int> p;
        while (r <= m && a[r].w == a[l].w)
        {
            auto [x, y, w, id] = a[r++];
            x = find(x);
            y = find(y);
            if (x == y)
                continue;
            ans[id] = 1;
            v[x].push_back({y, id});
            v[y].push_back({x, id});
            p.push_back(x);
            p.push_back(y);
        }
        for (int x : p)
            if (!dfn[x])
                dfs(x, 0);
        for (int x : p)
        {
            dfn[x] = 0;
            v[x].clear();
        }
        for (int i = l; i < r; ++i)
            fa[find(a[i].x)] = find(a[i].y);
    }
    for (int i = 1; i <= m; ++i)
        puts(ans[i] == 2 ? "ALWAYS" : ans[i] ? "SOMETIMES"
                                             : "NEVER");
}
