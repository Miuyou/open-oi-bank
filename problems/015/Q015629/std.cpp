#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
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
DSU d;
struct Edge
{
    int u, v, w;
    bool operator<(const Edge &b) const
    {
        return w < b.w;
    }
};
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector<Edge> e(m), f;
    for (auto &[u, v, w] : e)
        cin >> u >> v >> w;
    sort(e.begin(), e.end());
    d.init(n);
    long long cost = 0, best = 1LL << 60;
    int cnt = 0;
    for (auto t : e)
    {
        if (d.merge(t.u, t.v))
        {
            f.push_back(t);
            cost += t.w;
        }
    }
    if (d.cnt == 1)
    {
        best = cost;
        cnt = 1;
    }
    while (k--)
    {
        cin >> cost;
        auto h = f;
        for (int i = 1; i <= n; ++i)
        {
            int w;
            cin >> w;
            h.push_back({i, n + 1, w});
        }
        sort(h.begin(), h.end());
        d.init(n + 1);
        for (auto [u, v, w] : h)
            if (d.merge(u, v))
                cost += w;
        if (cost < best)
        {
            best = cost;
            cnt = 1;
        }
        else if (cost == best)
            ++cnt;
    }
    if (!cnt)
        cout << "-1 0";
    else
        cout << best << " " << cnt;
}
