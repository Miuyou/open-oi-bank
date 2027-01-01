#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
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
vector<Edge> g[N];
int x[N], a[N];
long long d[N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        a[i] = i;
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({n + v, w});
    }
    sort(a + 1, a + n + 1, [](int u, int v)
         { return make_pair(x[u], u) < make_pair(x[v], v); });
    for (int i = 1; i <= n; ++i)
    {
        int u = a[i], r = 2 * n + i, l = 3 * n + i;
        g[r].push_back({u, 0});
        g[l].push_back({u, 0});
        if (i < n)
        {
            int w = x[a[i + 1]] - x[u];
            g[n + u].push_back({r + 1, w + c});
            g[r].push_back({r + 1, w});
        }
        if (i > 1)
        {
            int w = x[u] - x[a[i - 1]];
            g[n + u].push_back({l - 1, w + c});
            g[l].push_back({l - 1, w});
        }
    }
    dijkstra(4 * n, 1, g, d);
    cout << (d[2 * n] == inf ? -1 : d[2 * n]);
}
