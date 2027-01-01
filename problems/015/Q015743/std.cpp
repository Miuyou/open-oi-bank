#include <bits/stdc++.h>
using namespace std;
const int N = 110;
struct DSU
{
    int fa[N], sz[N], cnt;
    void init(int n)
    {
        cnt = n;
        for (int i = 1; i <= n; ++i)
        {
            fa[i] = i;
            sz[i] = 1;
        }
    }
    int find(int x)
    {
        if (fa[x] == x)
            return x;
        return fa[x] = find(fa[x]);
    }
    bool merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return false;
        if (sz[x] < sz[y])
            swap(x, y);
        fa[y] = x;
        sz[x] += sz[y];
        --cnt;
        return true;
    }
};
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
struct Road
{
    int x, y, w, c;
};
DSU d;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<Road> e(m);
    for (auto &a : e)
        cin >> a.x >> a.y >> a.w >> a.c;
    sort(e.begin(), e.end(), [](Road a, Road b)
         { return a.w < b.w; });
    d.init(n);
    Dinic f(n + 1);
    for (int l = 0, r; l < m; l = r)
    {
        r = l;
        while (r < m && e[l].w == e[r].w)
            ++r;
        for (int i = l; i < r; ++i)
        {
            auto [x, y, w, c] = e[i];
            if (d.find(x) != d.find(y))
            {
                f.add(x, y, c);
                f.add(y, x, c);
            }
        }
        for (int i = l; i < r; ++i)
            d.merge(e[i].x, e[i].y);
    }
    cout << f.flow(1, n);
}
