#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
using Edge = pair<int, int>;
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
vector<Edge> g[N], h[N];
long long d[N], r[N];
int in[N], out[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        h[v].push_back({u, w});
    }
    dijkstra(n, 1, g, d);
    dijkstra(n, n, h, r);
    if (d[n] == inf)
    {
        cout << 0;
        return 0;
    }
    vector<Edge> e;
    for (int u = 1; u <= n; ++u)
    {
        for (auto [v, w] : g[u])
        {
            if (d[u] + w + r[v] == d[n])
            {
                ++out[u];
                ++in[v];
                e.push_back({u, v});
            }
        }
    }
    long long ans = 0;
    for (auto [u, v] : e)
        ans += 1LL * in[u] * out[v];
    cout << ans;
}
