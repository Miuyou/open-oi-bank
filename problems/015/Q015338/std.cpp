#include <bits/stdc++.h>
using namespace std;
const int N = 3001;
bitset<N> adj[N];
int deg[N], a[N], x[200010], y[200010];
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
        x[i] = u;
        y[i] = v;
        adj[u][v] = adj[v][u] = 1;
        ++deg[u];
        ++deg[v];
    }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int u = x[i], v = y[i];
        if (deg[u] - 1 < a[u] || deg[v] - 1 < a[v])
            continue;
        int same = (adj[u] & adj[v]).count();
        if (deg[u] + deg[v] - 2 - same >= a[u] + a[v])
            ++ans;
    }
    cout << ans;
}
