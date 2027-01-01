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
int part[N], cnt;
void dfs(int x, int pre)
{
    part[x] = (pre != 0);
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
            if (low[y] >= dfn[x])
                part[x]++;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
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
    for (int i = 1; i <= n; ++i)
    {
        if (dfn[i])
            continue;
        cnt++;
        dfs(i, 0);
    }
    for (int i = 1; i <= n; ++i)
    {
        int c = cnt - 1 + part[i], left = m - (int)v[i].size();
        putchar(left == n - 1 - c ? '1' : '0');
    }
    puts("");
}
