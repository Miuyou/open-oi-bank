#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 200;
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
vector<pair<int, int>> e[V + 1];
long long solve(int n, int x)
{
    d.init(n);
    long long sum = 0;
    auto add = [&](int a, int cost)
    {
        if (a < 1 || a > V)
            return;
        for (auto [u, v] : e[a])
        {
            if (d.merge(u, v))
                sum += cost;
        }
    };
    add(x, 0);
    for (int i = 1; i < V && d.cnt > 1; ++i)
    {
        add(x - i, i * i);
        add(x + i, i * i);
    }
    return sum;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, a;
        cin >> u >> v >> a;
        e[a].push_back({u, v});
    }
    long long best = 1LL << 60;
    int pos = 0;
    for (int x = 1; x <= V; ++x)
    {
        long long cost = solve(n, x);
        if (cost < best)
        {
            best = cost;
            pos = x;
        }
    }
    cout << best << " " << pos;
}
