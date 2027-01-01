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
bool vis[N];
int size_of(int x)
{
    vis[x] = true;
    int s = 1;
    for (auto e : v[x])
    {
        if (cut[e.id] && !vis[e.y])
            s += size_of(e.y);
    }
    return s;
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
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i, 0);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int s = size_of(i);
        ans += 1LL * s * (s - 1) / 2;
    }
    cout << ans;
}
