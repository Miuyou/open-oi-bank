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
    int n, m;
    cin >> n >> m;
    int s = 0, t = 2 * n + 1;
    Dinic f(t + 1);
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c;
        cin >> a >> b >> c;
        f.add(s, 2 * i - 1, a);
        f.add(2 * i - 1, 2 * i, b);
        f.add(2 * i, t, c);
        f.add(2 * i, 2 * i - 1, inf);
    }
    while (m--)
    {
        int u, x, v, y, w;
        cin >> u >> x >> v >> y >> w;
        int a = 2 * u - 2 + x, b = 2 * v - 2 + y;
        if (a != b)
            f.add(a, b, w);
    }
    cout << f.flow(s, t);
}
