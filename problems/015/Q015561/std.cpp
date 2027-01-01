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
vector<Edge> g[N];
long long da[N], db[N];
int main()
{
    int n, m, a, b;
    long long x, y;
    cin >> n >> m >> a >> b >> x >> y;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[v].push_back({u, w});
    }
    dijkstra(n, a, g, da);
    dijkstra(n, b, g, db);
    long long best = -1;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t = min(x - da[i], y - db[i]);
        if (t < 0)
            continue;
        if (t > best)
        {
            best = t;
            cnt = 1;
        }
        else if (t == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
