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
const int N = 250;
long long d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int s = 0, t = 1, a = n + m + 1, b = a + 1;
    Dinic f(b + 1);
    auto add = [&](int u, int v, long long l, long long r)
    {
        f.add(u, v, r - l);
        d[u] -= l;
        d[v] += l;
    };
    for (int i = 2; i <= n; ++i)
    {
        long long l, r;
        cin >> l >> r;
        add(i, s, l, r);
    }
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, k;
        cin >> u >> v >> k;
        sum += k;
        add(s, n + i, k, k);
        add(n + i, u, 0, k);
        add(n + i, v, 0, k);
    }
    int id = f.g[t].size();
    f.add(t, s, sum);
    long long need = 0;
    for (int i = 0; i < a; ++i)
    {
        if (d[i] > 0)
        {
            f.add(a, i, d[i]);
            need += d[i];
        }
        if (d[i] < 0)
            f.add(i, b, -d[i]);
    }
    if (f.flow(a, b) != need)
    {
        cout << 0;
        return 0;
    }
    for (int i = 0; i < a; ++i)
    {
        for (auto &e : f.g[i])
            if (e.v >= a)
                e.cap = 0;
    }
    f.g[t][id].cap = 0;
    f.g[s][f.g[t][id].rev].cap = 0;
    Dinic g = f;
    cout << f.flow(s, t) + g.flow(t, s) + 1;
}
