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
int n, m, a[N], sz[N], sum[N], total, ans[N];
void dfs(int x, int pre)
{
    dfn[x] = low[x] = ++tim;
    sz[x] = 1;
    sum[x] = a[x];
    int left = n - 1, water = total - a[x];
    for (auto e : v[x])
    {
        if (e.id == pre)
            continue;
        int y = e.y;
        if (!dfn[y])
        {
            dfs(y, e.id);
            low[x] = min(low[x], low[y]);
            sz[x] += sz[y];
            sum[x] += sum[y];
            if (low[y] >= dfn[x])
            {
                if (!sum[y])
                    ans[x] += sz[y];
                left -= sz[y];
                water -= sum[y];
            }
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (!water)
        ans[x] += left;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        total += a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
