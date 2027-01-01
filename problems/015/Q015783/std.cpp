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
int n, m;
long long a[N];
struct Group
{
    int l, r, p, q;
};
Group g[N];
bool check(long long d)
{
    int s = n + 1, t = n + 2;
    Dinic f(t + 1);
    long long bal[N] = {};
    auto add = [&](int u, int v, long long l, long long r)
    {
        f.add(u, v, r - l);
        bal[u] -= l;
        bal[v] += l;
    };
    for (int i = 1; i <= n; ++i)
        add(i - 1, i, max(0LL, a[i] - d), a[i] + d);
    for (int i = 1; i <= m; ++i)
    {
        auto [l, r, p, q] = g[i];
        add(r, l - 1, p, q);
    }
    long long need = 0;
    for (int i = 0; i <= n; ++i)
    {
        if (bal[i] > 0)
        {
            f.add(s, i, bal[i]);
            need += bal[i];
        }
        if (bal[i] < 0)
            f.add(i, t, -bal[i]);
    }
    return f.flow(s, t) == need;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long l = 0, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        cin >> g[i].l >> g[i].r >> g[i].p >> g[i].q;
        r += g[i].q;
    }
    for (int i = 1; i <= n; ++i)
        r = max(r, a[i]);
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
