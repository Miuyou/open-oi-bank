#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, dfn[N], low[N], r[N], f[18][N], tot;
vector<int> v[N];
void dfs(int x, int fa)
{
    dfn[x] = low[x] = ++tot;
    f[0][x] = fa;
    for (int i = 1; i < 18; ++i)
        f[i][x] = f[i - 1][f[i - 1][x]];
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        if (!dfn[y])
        {
            dfs(y, x);
            low[x] = min(low[x], low[y]);
        }
        else
            low[x] = min(low[x], dfn[y]);
    }
    r[x] = tot;
}
int get(int x, int z)
{
    if (dfn[x] < dfn[z] || dfn[x] > r[z])
        return 0;
    for (int i = 17; i >= 0; --i)
        if (dfn[f[i][x]] > dfn[z])
            x = f[i][x];
    return low[x] >= dfn[z] ? x : 0;
}
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        puts(x != z && y != z && get(x, z) == get(y, z) ? "YES" : "NO");
    }
}
