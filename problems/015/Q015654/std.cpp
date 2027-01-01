#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Info
{
    int val, cnt;
};
Info combine(Info a, Info b)
{
    if (a.val > b.val)
        return a;
    if (a.val < b.val)
        return b;
    return {a.val, a.cnt + b.cnt};
}
int fa[18][N], dep[N];
Info st[18][N];
vector<pair<int, int>> g[N];
void dfs(int x, int p)
{
    fa[0][x] = p;
    dep[x] = dep[p] + 1;
    for (auto [y, w] : g[x])
    {
        if (y == p)
            continue;
        st[0][y] = {w, 1};
        dfs(y, x);
    }
}
Info query(int x, int y)
{
    Info ans = {0, 0};
    if (dep[x] < dep[y])
        swap(x, y);
    int d = dep[x] - dep[y];
    for (int i = 0; i < 18; ++i)
    {
        if (d >> i & 1)
        {
            ans = combine(ans, st[i][x]);
            x = fa[i][x];
        }
    }
    if (x == y)
        return ans;
    for (int i = 17; i >= 0; --i)
    {
        if (fa[i][x] != fa[i][y])
        {
            ans = combine(ans, st[i][x]);
            ans = combine(ans, st[i][y]);
            x = fa[i][x];
            y = fa[i][y];
        }
    }
    return combine(ans, combine(st[0][x], st[0][y]));
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    dfs(1, 0);
    for (int i = 1; i < 18; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            int p = fa[i - 1][j];
            fa[i][j] = fa[i - 1][p];
            st[i][j] = combine(st[i - 1][j], st[i - 1][p]);
        }
    }
    long long ans = 0;
    for (int i = n; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        Info t = query(u, v);
        if (t.val == w)
            ans += t.cnt;
    }
    cout << ans;
}
