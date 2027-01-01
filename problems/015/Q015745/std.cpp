#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
struct Dinic
{
    struct Edge
    {
        int v, rev;
        long long cap;
    };
    vector<vector<Edge>> g;
    vector<int> dep, it;
    Dinic(int n) : g(n), dep(n), it(n) {}
    void add(int u, int v, long long c)
    {
        int i = g[u].size(), j = g[v].size();
        g[u].push_back({v, j, c});
        g[v].push_back({u, i, 0});
    }
    bool bfs(int s, int t)
    {
        fill(dep.begin(), dep.end(), -1);
        dep[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (auto &e : g[u])
            {
                if (e.cap && dep[e.v] == -1)
                {
                    dep[e.v] = dep[u] + 1;
                    q.push(e.v);
                }
            }
        }
        return dep[t] != -1;
    }
    long long send(int u, int t, long long f)
    {
        if (u == t)
            return f;
        for (int &i = it[u]; i < int(g[u].size()); ++i)
        {
            Edge &e = g[u][i];
            if (!e.cap || dep[e.v] != dep[u] + 1)
                continue;
            long long z = send(e.v, t, min(f, e.cap));
            if (z)
            {
                e.cap -= z;
                g[e.v][e.rev].cap += z;
                return z;
            }
        }
        return 0;
    }
    long long flow(int s, int t)
    {
        long long ans = 0;
        while (bfs(s, t))
        {
            fill(it.begin(), it.end(), 0);
            while (long long f = send(s, t, inf))
                ans += f;
        }
        return ans;
    }
};
int main()
{
    int n, m, t;
    long long k;
    cin >> n >> m >> t >> k;
    int s = 0, h = n * (t + 1) + 1;
    Dinic f(h + 1);
    f.add(s, 1, k);
    for (int i = 1; i < n; ++i)
    {
        int a;
        cin >> a;
        for (int j = 0; j < t; ++j)
            f.add(j * n + i, (j + 1) * n + i, a);
    }
    for (int j = 0; j <= t; ++j)
        f.add(j * n + n, h, k);
    while (m--)
    {
        int u, v, l, r, c;
        cin >> u >> v >> l >> r >> c;
        if (u != n)
            f.add(l * n + u, r * n + v, c);
    }
    cout << f.flow(s, h);
}
