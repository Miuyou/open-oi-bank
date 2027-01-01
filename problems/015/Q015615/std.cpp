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
long long d[N];
int cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    dijkstra(n, 1, g, d);
    for (int u = 1; u <= n; ++u)
    {
        if (d[u] == inf)
            continue;
        for (auto [v, w] : g[u])
            if (d[u] + w == d[v])
                ++cnt[v];
    }
    long long left = m, bad = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (cnt[i] == 1)
            --left;
        if (cnt[i] == 2)
            ++bad;
    }
    cout << left * (left - 1) / 2 - bad;
}
