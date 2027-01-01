#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using Edge = pair<int, long long>;
using State = pair<long long, int>;
void dijkstra(int n, int s, vector<Edge> g[], long long d[])
{
    priority_queue<State, vector<State>, greater<State>> q;
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({0, s});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        if (t != d[u])
            continue;
        for (auto [v, w] : g[u])
        {
            if (t + w < d[v])
            {
                d[v] = t + w;
                q.push({d[v], v});
            }
        }
    }
}
vector<Edge> g[N], h[N], e[N];
long long a[N], b[N], c[N], r[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, x, y;
        cin >> u >> v >> x >> y;
        g[u].push_back({v, x});
        h[v].push_back({u, x});
        e[u].push_back({v, y});
    }
    dijkstra(n, 1, g, a);
    dijkstra(n, 2, g, b);
    dijkstra(n, n - 1, h, c);
    dijkstra(n, n, h, r);
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != inf && b[i] != inf)
            e[n + 1].push_back({i, a[i] + b[i]});
    }
    dijkstra(n + 1, n + 1, e, f);
    long long ans = inf;
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] != inf && c[i] != inf && r[i] != inf)
            ans = min(ans, f[i] + c[i] + r[i]);
    }
    cout << (ans == inf ? -1 : ans);
}
