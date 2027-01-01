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
const int N = 110;
struct Course
{
    int l, r, w, c;
};
Course a[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].l >> a[i].r >> a[i].w >> a[i].c;
    sort(a + 1, a + n + 1, [](Course x, Course y)
         { return x.r < y.r; });
    long long best = 0;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = a[i].w;
        for (int j = 1; j < i; ++j)
        {
            if (a[j].r <= a[i].l)
                f[i] = max(f[i], f[j] + a[i].w);
        }
        best = max(best, f[i]);
    }
    int s = 0, t = 2 * n + 1;
    Dinic g(t + 1);
    for (int i = 1; i <= n; ++i)
    {
        g.add(i, n + i, a[i].c);
        if (f[i] == a[i].w)
            g.add(s, i, inf);
        if (f[i] == best)
            g.add(n + i, t, inf);
        for (int j = 1; j < i; ++j)
        {
            if (a[j].r <= a[i].l && f[j] + a[i].w == f[i])
                g.add(n + j, i, inf);
        }
    }
    cout << best << " " << g.flow(s, t);
}
