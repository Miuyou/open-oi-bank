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
DSU d;
long long a[N], b[N];
struct Edge
{
    int u, v, w;
};
int main()
{
    int n, m;
    cin >> n >> m;
    d.init(n);
    long long red = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        a[i] = 1 - c;
        b[i] = c;
        red += a[i];
    }
    vector<Edge> e(m);
    for (auto &[u, v, w] : e)
        cin >> u >> v >> w;
    sort(e.begin(), e.end(), [](Edge x, Edge y)
         { return x.w < y.w; });
    long long left = red * (n - red), ans = 0;
    for (auto [u, v, w] : e)
    {
        int x = d.find(u), y = d.find(v);
        if (x == y)
            continue;
        long long z = a[x] * b[y] + a[y] * b[x];
        left -= z;
        ans += w * z;
        d.merge(x, y);
        int r = d.find(x);
        a[r] = a[x] + a[y];
        b[r] = b[x] + b[y];
    }
    cout << left << " " << ans;
}
