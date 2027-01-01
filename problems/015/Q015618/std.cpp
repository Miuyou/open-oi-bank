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
long long d[N], mask[N];
int ord[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < k; ++i)
    {
        int x;
        cin >> x;
        mask[x] = 1LL << i;
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        h[v].push_back({u, w});
    }
    dijkstra(n, n, h, d);
    for (int i = 1; i <= n; ++i)
    {
        if (mask[i] && d[i] == inf)
        {
            cout << "-1 0";
            return 0;
        }
        ord[i] = i;
    }
    sort(ord + 1, ord + n + 1, [](int x, int y)
         { return d[x] > d[y]; });
    long long best = -1;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = ord[i];
        if (d[u] == inf)
            continue;
        if (mask[u] == (1LL << k) - 1)
        {
            if (d[u] > best)
            {
                best = d[u];
                cnt = 1;
            }
            else if (d[u] == best)
                ++cnt;
        }
        for (auto [v, w] : g[u])
        {
            if (d[u] == w + d[v])
                mask[v] |= mask[u];
        }
    }
    cout << best << " " << cnt;
}
