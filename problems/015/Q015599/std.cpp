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
struct Road
{
    int u, v, c, w;
};
vector<int> a[N];
vector<Edge> g[N];
int base[N];
long long d[N];
int id(int u, int c)
{
    return base[u] + (lower_bound(a[u].begin(), a[u].end(), c) - a[u].begin());
}
int main()
{
    int n, m, l;
    cin >> n >> m >> l;
    vector<Road> e(m);
    for (auto &[u, v, c, w] : e)
    {
        cin >> u >> v >> c >> w;
        a[u].push_back(c);
        a[v].push_back(c);
    }
    int tot = 2;
    for (int u = 1; u <= n; ++u)
    {
        auto &b = a[u];
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        int k = b.size();
        base[u] = tot + 1;
        tot += k;
        for (int i = 0; i < k; ++i)
        {
            int x = base[u] + i, j = (i + 1) % k;
            if (k > 1)
                g[x].push_back({base[u] + j, (b[j] - b[i] + l) % l});
            if (u == 1)
                g[1].push_back({x, 0});
            if (u == n)
                g[x].push_back({2, 0});
        }
    }
    for (auto [u, v, c, w] : e)
        g[id(u, c)].push_back({id(v, c), w});
    dijkstra(tot, 1, g, d);
    cout << (d[2] == inf ? -1 : d[2]);
}
