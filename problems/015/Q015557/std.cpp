#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Edge
{
    int v, c;
};
vector<Edge> g[N];
int dfn[N], fa[N], val[N], bad[N], good[N], tot, cnt;
void dfs(int x)
{
    dfn[x] = ++tot;
    for (auto [y, c] : g[x])
    {
        if (y == fa[x])
            continue;
        if (!dfn[y])
        {
            fa[y] = x;
            val[y] = val[x] ^ c;
            dfs(y);
            good[x] += good[y];
            bad[x] += bad[y];
        }
        else if (dfn[y] < dfn[x])
        {
            if ((val[x] ^ val[y]) == c)
            {
                ++good[x];
                --good[y];
            }
            else
            {
                ++bad[x];
                --bad[y];
                ++cnt;
            }
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
        g[v].push_back({u, c});
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i);
    int ans = cnt == 1;
    for (int i = 1; i <= n; ++i)
    {
        if (fa[i] && !good[i] && bad[i] == cnt)
            ++ans;
    }
    cout << ans;
}
