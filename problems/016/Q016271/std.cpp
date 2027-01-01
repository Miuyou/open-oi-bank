#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], fa[N], sz[N];
struct edge
{
    int x, y, w;
    bool operator<(const edge &b) const
    {
        return w > b.w;
    }
};
int find(int x)
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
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
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        if (b)
            merge(0, i);
    }
    vector<edge> e;
    long long ans = 0;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        if (c[u] != c[v])
            ans += w;
        else
            e.push_back({u, v, w});
    }
    sort(e.begin(), e.end());
    for (auto [x, y, w] : e)
        if (!merge(x, y))
            ans += w;
    if (sz[find(0)] != n + 1)
        ans = -1;
    cout << ans;
}
