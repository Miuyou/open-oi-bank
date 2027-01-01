#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> e[N];
int n, fa[N], q[N];
long long f[N], g[N];
bool ban[N];
long long solve()
{
    for (int i = n; i >= 1; --i)
    {
        int u = q[i];
        f[u] = 0;
        long long add = 0;
        for (auto [v, w] : e[u])
        {
            if (fa[v] != u)
                continue;
            f[u] += g[v];
            if (!ban[u] && !ban[v])
                add = max(add, f[v] + w - g[v]);
        }
        g[u] = f[u] + add;
    }
    return g[1];
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    int tot = 1, x = 0, y = 0, c = 0;
    q[1] = 1;
    fa[1] = -1;
    for (int i = 1; i <= tot; ++i)
    {
        int u = q[i];
        for (auto [v, w] : e[u])
        {
            if (!fa[v])
            {
                fa[v] = u;
                q[++tot] = v;
            }
            else if (fa[u] != v && fa[v] != u)
            {
                x = u;
                y = v;
                c = w;
            }
        }
    }
    long long ans = solve();
    ban[x] = ban[y] = true;
    cout << max(ans, solve() + c);
}
