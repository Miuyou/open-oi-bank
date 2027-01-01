#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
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
DSU allEdge, freeEdge;
struct Edge
{
    int u, v, w, c;
};
int ans[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<Edge> e(m);
    for (auto &[u, v, w, c] : e)
        cin >> u >> v >> w >> c;
    sort(e.begin(), e.end(), [](Edge a, Edge b)
         { return a.w < b.w; });
    vector<pair<int, int>> ask;
    for (int i = 1; i <= q; ++i)
    {
        int t;
        cin >> t;
        ask.push_back({t, i});
    }
    sort(ask.begin(), ask.end());
    allEdge.init(n);
    freeEdge.init(n);
    int p = 0;
    for (auto [t, i] : ask)
    {
        while (p < m && e[p].w <= t)
        {
            auto [u, v, w, c] = e[p++];
            allEdge.merge(u, v);
            if (!c)
                freeEdge.merge(u, v);
        }
        ans[i] = allEdge.cnt == 1 ? freeEdge.cnt - 1 : -1;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
