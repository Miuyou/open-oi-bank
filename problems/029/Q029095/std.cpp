#include <bits/stdc++.h>
using namespace std;

const int N = 50010;
const long long inf = 1LL << 60;
vector<pair<int, int>> adj[N];
int h[N], cnt[N];
long long g[N];

int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }
    fill(g + 1, g + n + 1, inf);
    g[s] = 0;
    set<pair<long long, int>> q;
    q.insert({h[s], s});
    while (!q.empty())
    {
        int x = q.begin()->second;
        q.erase(q.begin());
        ++cnt[x];
        if (x == t)
            break;
        for (auto [y, w] : adj[x])
        {
            long long cost = g[x] + w;
            if (cost >= g[y])
                continue;
            if (g[y] != inf)
                q.erase({g[y] + h[y], y});
            g[y] = cost;
            q.insert({g[y] + h[y], y});
        }
    }
    cout << (g[t] == inf ? -1 : g[t]) << '\n';
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << (i == n ? '\n' : ' ');
    return 0;
}
