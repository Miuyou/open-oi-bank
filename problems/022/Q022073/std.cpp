#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Edge
{
    int v, l, r, c, L, R, C;
};
vector<Edge> g[N];
long long b[N], ans;
bool ok = true;
void dfs(int u, int fa)
{
    for (auto [v, l, r, c, L, R, C] : g[u])
    {
        if (v == fa)
            continue;
        dfs(v, u);
        long long x = max(1LL * l, L + b[v]);
        if (x > min(1LL * r, R + b[v]))
            ok = false;
        else
            ans += x * c + (x - b[v]) * C;
        b[u] += b[v];
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v, l, r, c, L, R, C;
        cin >> u >> v >> l >> r >> c >> L >> R >> C;
        g[u].push_back({v, L, R, C, l, r, c});
        g[v].push_back({u, l, r, c, L, R, C});
    }
    dfs(1, 0);
    cout << (ok ? ans : -1);
}
