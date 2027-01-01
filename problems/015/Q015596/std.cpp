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
long long a[N], b[N], p[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    while (m--)
    {
        int u, v, x, y;
        cin >> u >> v >> x >> y;
        g[u].push_back({v, x});
        h[v].push_back({u, y});
    }
    dijkstra(n, 1, g, a);
    dijkstra(n, n, h, b);
    if (a[n] == inf)
    {
        cout << "-1 0";
        return 0;
    }
    long long best = a[n];
    int cnt = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == inf || b[i] == inf)
            continue;
        long long t = a[i] + p[i] + b[i];
        if (t < best)
        {
            best = t;
            cnt = 1;
        }
        else if (t == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
