#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int to, w;
};
vector<edge> e[N];
int c[N];
long long f[N], g[N];
void dfs(int x, int p)
{
    map<int, long long> best;
    long long s = 0;
    for (auto [y, w] : e[x])
    {
        if (y == p)
            continue;
        dfs(y, x);
        s += f[y];
        if (c[x] != c[y])
        {
            auto &v = best[c[y]];
            v = max(v, w + g[y] - f[y]);
        }
    }
    f[x] = g[x] = s;
    for (auto [color, v] : best)
    {
        f[x] += v;
        if (color != c[p])
            g[x] += v;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    long long ans = 0;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        ans += w;
    }
    dfs(1, 0);
    cout << ans - f[1];
}
