#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int dfn[N], tot, d[N], a[N];
vector<pair<int, int>> g[N];
char ans[N];
void dfs(int x, int edge)
{
    dfn[x] = ++tot;
    for (auto [y, i] : g[x])
    {
        if (i == edge)
            continue;
        if (!dfn[y])
        {
            dfs(y, i);
            d[x] += d[y];
            a[x] ^= a[y];
            if (!d[y])
                ans[i] = char('0' + a[y]);
        }
        else if (dfn[y] < dfn[x])
        {
            ++d[x];
            --d[y];
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
        ans[i] = '?';
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
        {
            dfs(i, 0);
            if (a[i])
            {
                cout << -1;
                return 0;
            }
        }
    for (int i = 1; i <= m; ++i)
        cout << ans[i];
}
